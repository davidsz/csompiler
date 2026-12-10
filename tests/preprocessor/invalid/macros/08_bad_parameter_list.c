// Must be rejected: malformed parameter list.
#define F(x y) x
int main(void)
{
    return F(1);
}
