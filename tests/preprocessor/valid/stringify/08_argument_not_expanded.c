// The operand of # is not macro-expanded first.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#define N 4
#define STR(x) #x
int main(void)
{
    return str_eq(STR(N), "N") ? 8 : 100;
}
