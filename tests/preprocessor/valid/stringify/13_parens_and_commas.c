// An argument with parenthesized commas is stringified as is.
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
    return str_eq(STR((a,b)), "(a,b)") && str_eq(STR(f(1, 2)), "f(1, 2)") ? 13 : 100;
}
