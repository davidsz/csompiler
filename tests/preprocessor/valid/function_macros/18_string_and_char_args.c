// Commas and parentheses inside string or char literals do not split args.
#define FIRST(a, b) a
#define SECOND(a, b) b
int main(void)
{
    char *s = FIRST("a,b)", 1);
    return (s[1] == ',') + SECOND(1, ',');
}
