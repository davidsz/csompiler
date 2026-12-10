# Tests

## Preprocessor tests

```
make
python3 tests/run_tests.py                 # everything
python3 tests/run_tests.py stringify paste # only some features
python3 tests/run_tests.py valid/ -v       # only valid tests, show compiler output
python3 tests/run_tests.py -q              # per-feature summary only
python3 tests/run_tests.py --list          # list tests
```

- `preprocessor/valid/<feature>/*.c`: the program must compile, and its exit code
  must match the same program built with `gcc -std=c17 -pedantic-errors`.
  Expected values are never written by hand; gcc is the reference.
- `preprocessor/invalid/<feature>/*.c`: csompiler must exit with a non-zero code
  without crashing. gcc must also reject the file, otherwise the test is
  reported as `BAD`.
- Helper headers live in subdirectories of a feature folder (`headers/`,
  `sys/`, ...). Only `.c` files directly inside a feature folder are tests.
- `// ARGS: -Isys` in a test file passes extra arguments (relative to the
  test's folder) to both csompiler and gcc. The `<...>` include tests use this.
- Tests run in a temporary copy of the suite, with the source passed by bare
  file name (so `__FILE__` is e.g. `"03_file.c"`).

The test programs only use C that csompiler already supports (no `const`, no
hex literals, no unsized arrays, no function pointers, one declarator per
declaration), so a failing valid test points at the preprocessor.

Note: while the preprocessor is unfinished, most invalid tests pass
trivially, because any `#` directive is rejected. They become meaningful once
the valid tests start passing.
