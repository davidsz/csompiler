// Escape sequences inside a string argument stay escaped (\t becomes \\t).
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
    return (int)sizeof(STR("\t\"")); // the string is "\t\" with escapes doubled
}
