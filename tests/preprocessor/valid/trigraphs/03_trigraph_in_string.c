// Trigraphs are replaced inside string literals too: "??!" is "|".
int main(void)
{
    char *s = "a??!b";
    return s[1] == '|' ? (int)sizeof("a??!b") : 100; // 4
}
