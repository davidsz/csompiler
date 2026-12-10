// Division truncates toward zero; modulo follows.

int main(void)
{
#if 7 / 2 == 3 && -7 / 2 == -3 && -7 % 2 == -1 && 7 % -2 == 1
    return 18;
#else
    return 100;
#endif
}
