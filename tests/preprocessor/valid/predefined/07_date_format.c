// __DATE__ has the form "Mmm dd yyyy" (11 characters).
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

int is_digit(char c)
{
    return c >= '0' && c <= '9';
}
int main(void)
{
    char *d = __DATE__;
    int ok = sizeof(__DATE__) == 12 && d[3] == ' ' && d[6] == ' '
             && (is_digit(d[4]) || d[4] == ' ') && is_digit(d[5])
             && is_digit(d[7]) && is_digit(d[8]) && is_digit(d[9]) && is_digit(d[10]);
    return ok ? 7 : 100;
}
