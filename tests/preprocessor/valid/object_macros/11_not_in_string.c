// Macros are not expanded inside string literals.
#define X 5
int main(void)
{
    char *s = "X";
    return s[0] == 'X' ? 11 : X;
}
