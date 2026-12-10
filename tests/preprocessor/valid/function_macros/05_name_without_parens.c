// A function-like macro name that is not followed by '(' is not expanded.
#define f(x) ((x) + 1)
int main(void)
{
    int f = 10;
    return f + f(1); // 10 + 2
}
