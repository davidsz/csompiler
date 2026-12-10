// Must be rejected: duplicate parameter names (C17 6.10.3p6).
#define F(x, x) x
int main(void)
{
    return F(1, 2);
}
