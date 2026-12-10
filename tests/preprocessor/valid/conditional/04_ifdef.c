// #ifdef tests whether a macro is defined.
#define FEATURE
int main(void)
{
    int x = 0;
#ifdef FEATURE
    x = x + 4;
#endif
#ifdef MISSING
    x = x + 100;
#endif
    return x;
}
