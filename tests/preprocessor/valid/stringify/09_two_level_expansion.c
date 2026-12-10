// The usual two-level trick stringifies the expanded value.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#define N 4
#define STR(x) #x
#define XSTR(x) STR(x)
int main(void)
{
    return str_eq(XSTR(N), "4") ? 9 : 100;
}
