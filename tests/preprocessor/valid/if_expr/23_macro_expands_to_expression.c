// A macro can expand to a whole expression with operators.
#define A 2
#define B 3
#define EXPR (A * B == 6) && A < B
int main(void)
{
#if EXPR
    return 23;
#else
    return 100;
#endif
}
