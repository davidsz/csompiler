// Macros in the condition are expanded.
#define V 3
int main(void)
{
#if V > 2 && V * 2 == 6
    return 4;
#else
    return 100;
#endif
}
