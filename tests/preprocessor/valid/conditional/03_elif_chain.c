// #elif chain: only the first true branch is used.
#define MODE 2
int main(void)
{
#if MODE == 1
    return 10;
#elif MODE == 2
    return 3;
#elif MODE == 2
    return 30;
#else
    return 40;
#endif
}
