// Arguments are substituted textually, so precedence leaks.
#define BAD_SQUARE(x) x * x
int main(void)
{
    return BAD_SQUARE(1 + 2); // 1 + 2 * 1 + 2 = 5, not 9
}
