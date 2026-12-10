// Must be rejected: defined( with no closing parenthesis.
#define X
#if defined(X
#endif
int main(void)
{
    return 0;
}
