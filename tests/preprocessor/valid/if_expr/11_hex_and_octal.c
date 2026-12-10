// Hexadecimal and octal literals.

int main(void)
{
#if 0x10 == 16 && 0XfF == 255 && 010 == 8 && 0 == 00
    return 11;
#else
    return 100;
#endif
}
