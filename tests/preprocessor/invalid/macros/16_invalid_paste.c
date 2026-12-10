// Must be rejected: pasting tokens that do not form a valid token (C17 6.10.3.3p3).
#define CAT(a, b) a ## b
int main(void)
{
    return 1 CAT(+, -) 1;
}
