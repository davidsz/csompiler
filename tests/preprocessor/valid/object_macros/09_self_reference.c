// A macro is not expanded again inside its own expansion (C17 6.10.3.4p2).
int main(void)
{
    int x = 3;
#define x x + 1
    return x; // x + 1 = 4, with no infinite recursion
}
