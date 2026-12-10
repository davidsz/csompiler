// Named parameters before '...' take the first arguments.
int add3(int a, int b, int c)
{
    return a * 100 + b * 10 + c;
}
#define CALL(f, ...) f(__VA_ARGS__)
int main(void)
{
    return CALL(add3, 0, 0, 2) + CALL(add3, 0, 1, 0); // 2 + 10
}
