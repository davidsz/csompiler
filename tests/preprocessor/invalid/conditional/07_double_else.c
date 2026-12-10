// Must be rejected: two #else in one conditional.
#if 0
#else
#else
#endif
int main(void)
{
    return 0;
}
