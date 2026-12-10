// # turns an argument into a string literal.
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
    return str_eq(STR(hello), "hello") ? 1 : 100;
}
