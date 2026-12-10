// __STDC_HOSTED__ is 1 for a hosted implementation.
int main(void)
{
#if __STDC_HOSTED__ == 1
    return 6;
#else
    return 100;
#endif
}
