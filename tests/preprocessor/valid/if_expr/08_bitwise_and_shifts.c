// Bitwise operators and shifts.

int main(void)
{
#if (6 & 3) == 2 && (6 | 3) == 7 && (6 ^ 3) == 5 && (1 << 4) == 16 && (256 >> 2) == 64
    return 8;
#else
    return 100;
#endif
}
