// The right operand of && and || is not evaluated when not needed.

int main(void)
{
#if (0 && (1 / 0)) == 0 && (1 || (1 / 0))
    return 6;
#else
    return 100;
#endif
}
