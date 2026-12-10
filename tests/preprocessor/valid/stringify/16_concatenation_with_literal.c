// A stringified argument is an ordinary string literal, so it can be concatenated.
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
    return str_eq("pre_" STR(fix), "pre_fix") ? 16 : 100;
}
