// Must be rejected: redefining a macro with a different body (C17 6.10.3p2).
#define X 1
#define X 2
int main(void)
{
    return X;
}
