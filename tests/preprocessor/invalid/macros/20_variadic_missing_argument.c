// Must be rejected: C17 needs at least one argument for "..." (C17 6.10.3p4).
#define F(a, ...) a
int main(void)
{
    return F(1);
}
