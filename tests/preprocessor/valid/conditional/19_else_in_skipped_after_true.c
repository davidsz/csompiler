// After a true #if, everything up to the matching #endif is skipped,
// including nested conditionals.
int main(void)
{
#if 1
    int x = 19;
#else
#  if 1
    int x = 100;
#  endif
#endif
    return x;
}
