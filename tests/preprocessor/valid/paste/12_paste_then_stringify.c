// The result of ## can be passed on and stringified.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#define STR(x) #x
#define XSTR(x) STR(x)
#define CAT(a, b) XSTR(a##b)
int main(void)
{
    return str_eq(CAT(foo, bar), "foobar") ? 12 : 100;
}
