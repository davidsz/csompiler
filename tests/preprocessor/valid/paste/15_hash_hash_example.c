// C17 6.10.3.3 EXAMPLE: # ## # makes a ## token that is not an operator.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#define hash_hash # ## #
#define mkstr(a) # a
#define in_between(a) mkstr(a)
#define join(c, d) in_between(c hash_hash d)
int main(void)
{
    return str_eq(join(x, y), "x ## y") ? 15 : 100;
}
