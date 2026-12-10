// Phase 2: backslash-newline continues a #define on the next line.
#define VALUE 1 + \
    2
int main(void)
{
    return VALUE * 3; // 1 + 2 * 3 = 7, not 9
}
