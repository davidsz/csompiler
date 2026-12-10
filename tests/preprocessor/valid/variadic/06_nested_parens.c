// Commas in nested parentheses stay inside a single variable argument.
int add(int a, int b)
{
    return a + b;
}

#define REST(x, ...) __VA_ARGS__
int add3(int a, int b, int c)
{
    return a + b + c;
}
int main(void)
{
    return add3(REST(0, add(1, 2), add(3, 4), 5)); // 3 + 7 + 5
}
