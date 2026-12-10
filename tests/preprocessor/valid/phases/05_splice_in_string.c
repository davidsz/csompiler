// Phase 2: a line splice inside a string literal joins the two halves.
int main(void)
{
    char *s = "ab\
cd";
    return (s[2] == 'c') * 10 + (int)sizeof("ab\
cd"); // 10 + 5
}
