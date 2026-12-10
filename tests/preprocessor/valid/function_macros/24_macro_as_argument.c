// A function-like macro name can be passed as an argument and invoked.
#define APPLY(m, x) m(x)
#define DOUBLE(x) (2 * (x))
int main(void)
{
    return APPLY(DOUBLE, 12);
}
