// Must be rejected: modulo by zero in an evaluated #if expression.
#if 1 % 0
#endif
int main(void)
{
    return 0;
}
