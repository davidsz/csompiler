// A comment in the argument becomes whitespace, then a single space.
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
    return str_eq(STR(a/* c */b), "a b") ? 11 : 100;
}
