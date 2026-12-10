// Whitespace between argument tokens becomes a single space.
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
    return str_eq(STR(a   +    b), "a + b") ? 2 : 100;
}
