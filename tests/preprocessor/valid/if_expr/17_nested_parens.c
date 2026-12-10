// Deeply nested parentheses.

int main(void)
{
#if ((((1 + 2) * (3 + 4)) - 1) / 4) == 5
    return 17;
#else
    return 100;
#endif
}
