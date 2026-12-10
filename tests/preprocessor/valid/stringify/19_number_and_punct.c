// Numbers and punctuation are stringified exactly as written.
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
    return str_eq(STR(1.5e3 + 0x1F), "1.5e3 + 0x1F") ? 19 : 100;
}
