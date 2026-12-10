// Character constants, including escape sequences.

int main(void)
{
#if 'A' == 65 && '0' + 1 == '1' && '\n' == 10 && '\0' == 0 && '\\' == 92
    return 12;
#else
    return 100;
#endif
}
