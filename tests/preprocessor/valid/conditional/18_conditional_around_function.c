// Conditionals can include or exclude whole functions.
#define USE_FAST 1
#if USE_FAST
int compute(void)
{
    return 18;
}
#else
int compute(void)
{
    return 100;
}
#endif
int main(void)
{
    return compute();
}
