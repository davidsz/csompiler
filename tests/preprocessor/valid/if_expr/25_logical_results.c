// &&, || and comparisons give exactly 0 or 1.

int main(void)
{
#if (5 && 7) == 1 && (0 || 9) == 1 && (3 < 4) + (4 < 3) == 1
    return 25;
#else
    return 100;
#endif
}
