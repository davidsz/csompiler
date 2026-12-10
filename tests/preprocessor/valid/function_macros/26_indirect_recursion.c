// f -> g -> f: the inner f is painted blue and calls the real function.
int f(int x)
{
    return x * 10;
}
#define f(x) g(x)
#define g(x) f(x) + 1
int main(void)
{
    return f(2); // f(2) + 1 = 21
}
