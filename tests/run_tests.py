#!/usr/bin/env python3
"""Test runner for the csompiler preprocessor test suite.

Layout:
    tests/preprocessor/valid/<feature>/*.c    must compile; the program's exit
                                              code must match gcc's build
    tests/preprocessor/invalid/<feature>/*.c  must be rejected (non-zero exit
                                              code from the compiler)

Helper headers live in subdirectories of a feature folder (e.g.
valid/include/headers/). Only *.c files directly inside a feature folder are
tests.

Optional per-test directive, on its own line anywhere in the test file:
    // ARGS: -Isys
Extra compiler arguments, relative to the test's directory. They are passed to
both csompiler and gcc.

The expected exit code always comes from gcc (-std=c17 -pedantic-errors), so
no expected values are written by hand. gcc must also reject every invalid
test; when gcc disagrees with a test, the test is reported as BAD.

Each test runs in a temporary copy of the suite, with the working directory
set to the test's folder and the source passed by bare filename. This keeps
__FILE__ predictable and keeps build outputs out of the repo.
"""

import argparse
import os
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parent
SUITES = ["preprocessor"]
GCC_FLAGS = ["-std=c17", "-pedantic-errors"]
COMPILE_TIMEOUT = 10
RUN_TIMEOUT = 5

GREEN, RED, YELLOW, BOLD, RESET = "\033[32m", "\033[31m", "\033[33m", "\033[1m", "\033[0m"


@dataclass
class Test:
    rel: Path          # path relative to tests/, e.g. preprocessor/valid/macro/01_x.c
    suite: str
    kind: str          # "valid" | "invalid"
    feature: str
    args: list = field(default_factory=list)

    @property
    def group(self):
        return f"{self.kind}/{self.feature}"


@dataclass
class Result:
    test: Test
    status: str        # PASS | FAIL | BAD
    reason: str = ""
    details: str = ""


def discover(filters):
    tests = []
    for suite in SUITES:
        for kind in ("valid", "invalid"):
            base = ROOT / suite / kind
            if not base.is_dir():
                continue
            for feature_dir in sorted(p for p in base.iterdir() if p.is_dir()):
                for src in sorted(feature_dir.glob("*.c")):
                    rel = src.relative_to(ROOT)
                    # A filter matches at the start of a path component, so
                    # "valid/" does not also select "invalid/".
                    if filters and not any("/" + f in "/" + str(rel) for f in filters):
                        continue
                    args = []
                    for line in src.read_text(errors="replace").splitlines():
                        s = line.strip()
                        if s.startswith("// ARGS:"):
                            args += s[len("// ARGS:"):].split()
                    tests.append(Test(rel, suite, kind, feature_dir.name, args))
    return tests


def run(cmd, cwd, timeout):
    try:
        p = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True,
                           errors="replace", timeout=timeout)
        return p.returncode, p.stdout + p.stderr, False
    except subprocess.TimeoutExpired as e:
        out = (e.stdout or b"") + (e.stderr or b"")
        if isinstance(out, bytes):
            out = out.decode(errors="replace")
        return None, out, True


def tail(text, lines=15):
    parts = text.rstrip().splitlines()
    return "\n".join(parts[-lines:])


def run_test(test, work, compiler):
    src = work / test.rel
    cwd = src.parent
    name = src.name
    stem = src.stem

    # Reference behaviour from gcc
    gcc_bin = cwd / f"{stem}.gcc.out"
    rc, gcc_out, _ = run(["gcc", *GCC_FLAGS, *test.args, name, "-o", str(gcc_bin)],
                         cwd, COMPILE_TIMEOUT)
    if test.kind == "invalid":
        if rc == 0:
            return Result(test, "BAD", "gcc accepts this invalid test")
    else:
        if rc != 0:
            return Result(test, "BAD", "gcc rejects this valid test", tail(gcc_out))
        exp_rc, _, to = run([str(gcc_bin)], cwd, RUN_TIMEOUT)
        if to:
            return Result(test, "BAD", "gcc-built binary timed out")

    # csompiler
    rc, out, timed_out = run([str(compiler), *test.args, name], cwd, COMPILE_TIMEOUT)
    if timed_out:
        return Result(test, "FAIL", f"compiler timed out (>{COMPILE_TIMEOUT}s)", tail(out))
    if test.kind == "invalid":
        if rc == 0:
            return Result(test, "FAIL", "compiler accepted invalid program")
        if rc < 0:
            return Result(test, "FAIL", f"compiler crashed (signal {-rc})", tail(out))
        return Result(test, "PASS")

    if rc != 0:
        why = f"compiler crashed (signal {-rc})" if rc < 0 else f"compile failed (exit {rc})"
        return Result(test, "FAIL", why, tail(out))
    binary = cwd / stem
    if not binary.exists():
        return Result(test, "FAIL", "compiler produced no executable", tail(out))
    got_rc, run_out, to = run([str(binary)], cwd, RUN_TIMEOUT)
    if to:
        return Result(test, "FAIL", "program timed out")
    if got_rc != exp_rc:
        return Result(test, "FAIL", f"wrong exit code: expected {exp_rc}, got {got_rc}",
                      tail(run_out))
    return Result(test, "PASS")


def main():
    ap = argparse.ArgumentParser(description="Run the csompiler preprocessor tests.")
    ap.add_argument("filters", nargs="*",
                    help="only run tests with a path component starting with one of "
                         "these strings (e.g. 'stringify', 'valid/', 'invalid/include')")
    ap.add_argument("--compiler", default=str(REPO / "build" / "csompiler"),
                    help="compiler under test (default: build/csompiler)")
    ap.add_argument("-v", "--verbose", action="store_true",
                    help="show failure details (compiler output)")
    ap.add_argument("-q", "--quiet", action="store_true",
                    help="print only the summary table")
    ap.add_argument("-x", "--failfast", action="store_true",
                    help="stop at the first failure")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--list", action="store_true", help="list the tests and exit")
    ap.add_argument("--keep", action="store_true",
                    help="keep the temporary work directory")
    ap.add_argument("--no-color", action="store_true")
    opts = ap.parse_args()

    global GREEN, RED, YELLOW, BOLD, RESET
    if opts.no_color or not sys.stdout.isatty():
        GREEN = RED = YELLOW = BOLD = RESET = ""

    tests = discover(opts.filters)
    if opts.list:
        for t in tests:
            print(t.rel)
        return 0
    if not tests:
        print("No tests matched.")
        return 1

    compiler = Path(opts.compiler).resolve()
    if not compiler.is_file():
        print(f"Compiler not found: {compiler} (run 'make' first)")
        return 1
    if shutil.which("gcc") is None:
        print("gcc is required for computing the expected results.")
        return 1

    work = Path(tempfile.mkdtemp(prefix="csompiler-tests-"))
    for suite in SUITES:
        shutil.copytree(ROOT / suite, work / suite)

    results = []
    try:
        jobs = 1 if opts.failfast else max(1, opts.jobs)
        with ThreadPoolExecutor(jobs) as pool:
            futures = [pool.submit(run_test, t, work, compiler) for t in tests]
            for fut in futures:
                r = fut.result()
                results.append(r)
                if not opts.quiet and r.status != "PASS":
                    color = RED if r.status == "FAIL" else YELLOW
                    print(f"{color}{r.status}{RESET} {r.test.rel}: {r.reason}")
                    if opts.verbose and r.details:
                        print("    " + r.details.replace("\n", "\n    "))
                if opts.failfast and r.status != "PASS":
                    break
    finally:
        if opts.keep:
            print(f"Work directory kept at: {work}")
        else:
            shutil.rmtree(work, ignore_errors=True)

    # Per-feature summary
    groups = {}
    for r in results:
        g = groups.setdefault(r.test.group, {"PASS": 0, "FAIL": 0, "BAD": 0})
        g[r.status] += 1

    width = max(len(g) for g in groups) + 2
    print()
    print(f"{BOLD}{'feature':<{width}}{'pass':>6}{'total':>7}{'':>3}{RESET}")
    for name in sorted(groups):
        g = groups[name]
        total = sum(g.values())
        color = GREEN if g["PASS"] == total else (RED if g["PASS"] == 0 else YELLOW)
        bad = f"  ({g['BAD']} bad)" if g["BAD"] else ""
        print(f"{name:<{width}}{color}{g['PASS']:>6}{RESET}{total:>7}{bad}")

    passed = sum(r.status == "PASS" for r in results)
    bad = sum(r.status == "BAD" for r in results)
    total = len(results)
    color = GREEN if passed == total else RED
    print(f"\n{BOLD}Total:{RESET} {color}{passed}/{total} passed{RESET}"
          + (f", {YELLOW}{bad} bad tests{RESET}" if bad else ""))
    return 0 if passed == total else 1


if __name__ == "__main__":
    sys.exit(main())
