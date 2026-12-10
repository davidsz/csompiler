// Redefining a macro identically is allowed. Only the presence of
// whitespace between tokens must match, not its amount.
#define X (1 + 2)
#define X (1   +   2)
#define X /* comment */ (1 /* c */ + 2)
int main(void)
{
    return X;
}
