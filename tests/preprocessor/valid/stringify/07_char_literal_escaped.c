// A " or \ in a character constant argument is escaped too.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#define STR(x) #x
int main(void)
{
    return str_eq(STR('"'), "'\"'") && str_eq(STR('\n'), "'\\n'") ? 7 : 100;
}
