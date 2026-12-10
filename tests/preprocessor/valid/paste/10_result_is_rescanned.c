// The pasted token is rescanned and can be a macro name.
#define AB 33
#define CAT(a, b) a##b
int main(void)
{
    return CAT(A, B);
}
