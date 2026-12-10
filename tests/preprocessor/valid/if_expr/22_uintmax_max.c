// The largest uintmax_t value and wraparound.

int main(void)
{
#if 18446744073709551615u == -1 && 18446744073709551615u + 1 == 0
    return 22;
#else
    return 100;
#endif
}
