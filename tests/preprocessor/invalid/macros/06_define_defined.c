// Must be rejected: "defined" cannot be defined as a macro (C17 6.10.8p2).
#define defined 1
int main(void)
{
    return 0;
}
