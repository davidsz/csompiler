// Must be rejected: "..." must be the last parameter.
#define F(..., x) x
int main(void)
{
    return F(1, 2);
}
