// ## can build multi-character operators.
#define CAT(a, b) a##b
int main(void)
{
    int x = 2;
    x CAT(+, =) 3;
    return x CAT(<, <) 2; // 5 << 2 = 20
}
