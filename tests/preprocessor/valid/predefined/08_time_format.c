// __TIME__ has the form "hh:mm:ss" (8 characters).
int is_digit(char c)
{
    return c >= '0' && c <= '9';
}
int main(void)
{
    char *t = __TIME__;
    int ok = sizeof(__TIME__) == 9 && t[2] == ':' && t[5] == ':'
             && is_digit(t[0]) && is_digit(t[1]) && is_digit(t[3])
             && is_digit(t[4]) && is_digit(t[6]) && is_digit(t[7]);
    return ok ? 8 : 100;
}
