// Phase 3: a comment inside a directive is replaced by one space.
#define VALUE 4 /* a comment */ + 1
int main(void)
{
    return VALUE * 2; // 4 + 1 * 2 = 6
}
