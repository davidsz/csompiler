// Must be rejected: a macro invocation with too few arguments in #if.
#define F(a, b) a + b
#if F(1)
#endif
int main(void)
{
    return 0;
}
