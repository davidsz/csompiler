// A \ in a string-literal argument is escaped as \\.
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
    return str_eq(STR("a\n"), "\"a\\n\"") ? (int)sizeof(STR("a\n")) : 100;
}
