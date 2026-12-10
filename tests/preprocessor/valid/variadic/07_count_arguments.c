// A common idiom: counting arguments with a helper macro.
#define NARGS_(a, b, c, d, e, N, ...) N
#define NARGS(...) NARGS_(__VA_ARGS__, 5, 4, 3, 2, 1, 0)
int main(void)
{
    return NARGS(x, y, z) * 10 + NARGS(q); // 31
}
