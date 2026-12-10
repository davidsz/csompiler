// #line can also set __FILE__.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

int main(void)
{
#line 20 "renamed.c"
    return str_eq(__FILE__, "renamed.c") ? __LINE__ : 100; // 20
}
