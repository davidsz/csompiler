// Must be rejected: a directive name cannot come from macro expansion.
#define D define
#D X 1
int main(void)
{
    return 0;
}
