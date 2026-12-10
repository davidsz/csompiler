// __LINE__ can be stringified with the two-level trick.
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
int main(void)
{
    return str_eq(XSTR(__LINE__), "16") ? 14 : 100;
}
