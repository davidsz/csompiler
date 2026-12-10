// Must be rejected: floating constants are not allowed in #if (C17 6.10.1p1).
#if 1.0
#endif
int main(void)
{
    return 0;
}
