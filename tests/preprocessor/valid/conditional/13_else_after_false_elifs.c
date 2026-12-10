// #else is taken when the #if and all #elifs are false.
int main(void)
{
#if 0
    return 100;
#elif 0
    return 101;
#elif 1 - 1
    return 102;
#else
    return 13;
#endif
}
