// Must be rejected: an invocation with no closing parenthesis.
#define F(a) a
int main(void)
{
    return F(1;
}
int g(void)
{
    return 0;
}
