// Whitespace around ## does not matter.
#define CAT(a, b) a    ##    b
int main(void)
{
    int ab = 18;
    return CAT(a, b);
}
