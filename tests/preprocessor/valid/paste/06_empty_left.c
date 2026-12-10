// Pasting with an empty argument gives the other operand (placemarker).
#define CAT(a, b) a##b
int main(void)
{
    int y = 6;
    return CAT(, y);
}
