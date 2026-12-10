// Stringifying an empty argument gives "".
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
    return sizeof(STR()) == 1 ? 10 : 100;
}
