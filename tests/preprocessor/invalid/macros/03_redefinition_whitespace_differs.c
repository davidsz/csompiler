// Must be rejected: redefinition where the presence of whitespace differs.
#define X (1+2)
#define X (1 + 2)
int main(void)
{
    return X;
}
