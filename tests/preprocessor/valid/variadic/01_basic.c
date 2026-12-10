// __VA_ARGS__ is replaced by all the variable arguments, commas included.
int add3(int a, int b, int c)
{
    return a + b + c;
}
#define CALL(...) add3(__VA_ARGS__)
int main(void)
{
    return CALL(1, 2, 3);
}
