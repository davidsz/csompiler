// Must be rejected: unbalanced parentheses in #if.
#if (1 + 2
#endif
int main(void)
{
    return 0;
}
