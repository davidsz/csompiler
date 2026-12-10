// #__VA_ARGS__ stringifies all the variable arguments with their commas.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#define STR(...) #__VA_ARGS__
int main(void)
{
    return str_eq(STR(a, b,c), "a, b,c") ? 4 : 100;
}
