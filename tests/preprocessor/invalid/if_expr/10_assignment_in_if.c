// Must be rejected: assignment is not allowed in #if (C17 6.6p3).
#if X = 1
#endif
int main(void)
{
    return 0;
}
