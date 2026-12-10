// Must be rejected: #undef with extra tokens.
#define X 1
#undef X Y
int main(void)
{
    return 0;
}
