// A keyword may be used as a macro name.
int main(void)
{
#define int long
    int x = 3;
#undef int
    return (int)sizeof(x); // 8: 'x' was declared long
}
