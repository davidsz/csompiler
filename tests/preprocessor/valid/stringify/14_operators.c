// Stringifying multi-character operators keeps them intact.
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
    return str_eq(STR(a<<=b->c), "a<<=b->c") ? 14 : 100;
}
