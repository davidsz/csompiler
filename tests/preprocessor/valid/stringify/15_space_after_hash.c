// Whitespace between # and the parameter name is allowed.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#define STR(x) # x
int main(void)
{
    return str_eq(STR(abc), "abc") ? 15 : 100;
}
