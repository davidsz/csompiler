// Arguments are fully macro-expanded before substitution.
#define N 4
#define TWICE(x) (2 * (x))
int main(void)
{
    return TWICE(N);
}
