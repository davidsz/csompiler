// Must be rejected: ++ is not allowed in #if (C17 6.6p3).
#define X 1
#if X++
#endif
int main(void)
{
    return 0;
}
