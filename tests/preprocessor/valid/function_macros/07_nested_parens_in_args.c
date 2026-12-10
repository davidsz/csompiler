// A comma inside nested parentheses does not split arguments.
int add(int a, int b)
{
    return a + b;
}
#define TWICE(x) (2 * (x))
int main(void)
{
    return TWICE(add(3, 4)); // 14
}
