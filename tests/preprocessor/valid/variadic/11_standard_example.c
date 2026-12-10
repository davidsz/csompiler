// Adapted from C17 6.10.3.5 EXAMPLE 7.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

int calls;
int fake_puts(char *s)
{
    calls = calls + 1;
    return s[0];
}
int fake_printf(char *fmt, int a, int b)
{
    return fmt[0] + a + b;
}
#define showlist(...) fake_puts(#__VA_ARGS__)
#define report(test, ...) ((test) ? fake_puts(#test) : fake_printf(__VA_ARGS__))
int main(void)
{
    int x = 1;
    int y = 2;
    int r1 = showlist(The first, second, and third items.); // 'T'
    int r2 = report(x > y, "x is %d but y is %d", x, y);  // false: fake_printf -> 'x' + 3
    return (r1 == 'T') + (r2 == 'x' + 3) * 2 + calls * 4; // 1 + 2 + 4
}
