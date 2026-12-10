// Comment delimiters inside string literals are not comments.
int main(void)
{
    char *s = "/* not a comment */";
    char *t = "// also not";
    return (int)sizeof("/* not a comment */") + (t[0] == '/'); // 20 + 1
}
