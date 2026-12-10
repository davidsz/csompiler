// Must be rejected: unterminated conditional inside a function body.

int main(void)
{
#ifdef X
    return 1;
#else
    return 0;
}
