// The conditional operator works in #if.

int main(void)
{
#if (1 ? 7 : 8) == 7 && (0 ? 7 : 8) == 8 && (1 ? 0 ? 1 : 2 : 3) == 2
    return 7;
#else
    return 100;
#endif
}
