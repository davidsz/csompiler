// Pasting two empty arguments gives nothing.
#define CAT(a, b) a##b
int main(void)
{
    return 8 CAT(, );
}
