// A '#' inside a string literal is not a directive.
int main(void)
{
    char *s = "#define X 1";
    return s[0] == '#' ? 13 : 1;
}
