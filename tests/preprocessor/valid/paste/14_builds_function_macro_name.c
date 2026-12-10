// The pasted name can be a function-like macro and is then invoked.
#define fn(x) ((x) * 2)
#define CAT(a, b) a##b
int main(void)
{
    return CAT(f, n)(7);
}
