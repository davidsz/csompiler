// Directives may appear anywhere, including inside a function body.
int main(void)
{
    int x = 1;
#define INC x = x + 1;
    INC INC INC
#undef INC
    return x; // 4
}
