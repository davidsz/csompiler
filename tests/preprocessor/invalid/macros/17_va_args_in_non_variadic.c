// Must be rejected: __VA_ARGS__ outside a variadic macro (C17 6.10.3p5).
#define F(x) __VA_ARGS__
int main(void)
{
    return F(1);
}
