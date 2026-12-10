// The variable arguments are macro-expanded before substitution.
#define N 6
#define ID(...) __VA_ARGS__
int main(void)
{
    return ID(N) * ID(2);
}
