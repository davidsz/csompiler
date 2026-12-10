// Must be rejected: extra tokens after #else.
#if 0
#else garbage
#endif
int main(void)
{
    return 0;
}
