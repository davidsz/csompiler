// Must be rejected: an object-like macro needs whitespace after its name (C17 6.10.3p3).
#define X+1 2
int main(void)
{
    return X;
}
