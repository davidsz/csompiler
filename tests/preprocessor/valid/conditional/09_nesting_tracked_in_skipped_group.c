// Conditionals nested in a skipped group are still counted, so their
// #else and #endif are not mistaken for the outer ones.
int main(void)
{
#if 0
#  if 1
    return 100;
#  else
    return 101;
#  endif
    return 102;
#else
    return 9;
#endif
}
