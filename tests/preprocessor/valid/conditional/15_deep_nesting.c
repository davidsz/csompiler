// Deeply nested conditionals.
int main(void)
{
    int x = 0;
#if 1
#if 1
#if 0
    x = 100;
#elif 1
#if 1
#if 1
    x = 15;
#endif
#endif
#endif
#endif
#endif
    return x;
}
