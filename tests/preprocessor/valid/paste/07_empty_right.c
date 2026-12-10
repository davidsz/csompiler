// Pasting with an empty right operand gives the left operand.
#define CAT(a, b) a##b
int main(void)
{
    int x = 7;
    return CAT(x, );
}
