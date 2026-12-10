// __STDC_VERSION__ is 201710L for C17.
int main(void)
{
#if __STDC_VERSION__ == 201710L
    return 5;
#else
    return 100;
#endif
}
