// ## joins two tokens into one identifier.
#define CAT(a, b) a##b
int main(void)
{
    int xy = 7;
    return CAT(x, y);
}
