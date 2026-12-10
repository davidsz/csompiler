// Must be rejected: # in a function-like macro must be followed by a parameter (C17 6.10.3.2p1).
#define F(x) #y
int main(void)
{
    return 0;
}
