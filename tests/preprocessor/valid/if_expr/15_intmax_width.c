// #if uses intmax_t (64 bits), so int overflow does not happen.

int main(void)
{
#if 2147483647 + 1 > 0 && 4294967296 > 4294967295 && 9223372036854775807 > 0
    return 15;
#else
    return 100;
#endif
}
