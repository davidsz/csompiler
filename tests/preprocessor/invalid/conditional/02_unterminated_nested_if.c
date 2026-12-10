// Must be rejected: a nested #if without its #endif.
#if 1
#if 0
#endif
int main(void)
{
    return 0;
}
