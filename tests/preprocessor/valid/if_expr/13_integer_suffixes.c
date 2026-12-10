// Integer suffixes are accepted.

int main(void)
{
#if 10UL == 10 && 5L == 5 && 7u == 7 && 3LL == 3 && 2ull == 2
    return 13;
#else
    return 100;
#endif
}
