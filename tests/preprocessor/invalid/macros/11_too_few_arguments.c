// Must be rejected: too few arguments in an invocation (C17 6.10.3p4).
#define F(a, b) a + b
int main(void)
{
    return F(1);
}
