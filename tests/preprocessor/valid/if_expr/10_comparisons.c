// All comparison operators.

int main(void)
{
#if 1 < 2 && 2 <= 2 && 3 > 2 && 3 >= 3 && 4 == 4 && 4 != 5
    return 10;
#else
    return 100;
#endif
}
