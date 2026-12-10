// Arithmetic in #if follows normal precedence.

int main(void)
{
#if 2 + 3 * 4 == 14 && (2 + 3) * 4 == 20
    return 1;
#else
    return 100;
#endif
}
