// A function-like macro that refers to its own name: the inner f is not
// expanded again, so it calls the real function f.
int f(int x)
{
    return x * 10;
}
#define f(x) (f(x) + 1)
int main(void)
{
    return f(3); // f(3) + 1 = 31
}
