// Identifiers left after expansion count as 0.

int main(void)
{
#if UNDEFINED == 0 && !UNDEFINED && UNDEFINED + 1 == 1
    return 3;
#else
    return 100;
#endif
}
