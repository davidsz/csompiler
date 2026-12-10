// Operands of ## are not macro-expanded before pasting.
#define N 9
#define CAT(a, b) a##b
int main(void)
{
    int N1 = 3;
    return CAT(N, 1); // N1, not 91
}
