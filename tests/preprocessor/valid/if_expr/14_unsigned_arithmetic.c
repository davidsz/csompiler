// An unsigned operand makes the comparison unsigned (uintmax_t).

int main(void)
{
#if -1 > 0u && (0u - 1) > 0
    return 14;
#else
    return 100;
#endif
}
