// The variable argument may be empty when a trailing comma is given.
#define F(a, ...) a __VA_ARGS__
int main(void)
{
    return F(9, ) + F(0, + 1); // 9 + 1
}
