// #ifndef tests whether a macro is not defined.
#define FEATURE
int main(void)
{
    int x = 0;
#ifndef FEATURE
    x = x + 100;
#endif
#ifndef MISSING
    x = x + 5;
#endif
    return x;
}
