// Nested conditionals.
#define A 1
int main(void)
{
#if A
#  ifdef B
    return 100;
#  else
#    if A + 1 == 2
    return 6;
#    else
    return 101;
#    endif
#  endif
#else
    return 102;
#endif
}
