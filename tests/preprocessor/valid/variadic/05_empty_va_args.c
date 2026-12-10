// A variadic-only macro can be invoked with no arguments.
#define F(...) 5 __VA_ARGS__
int main(void)
{
    return F() + F(+ 1); // 5 + 5 + 1
}
