// A parameter can be used both with # (unexpanded) and plainly (expanded).
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#define N 17
#define BOTH(x) #x, x
int pick(char *s, int v)
{
    return str_eq(s, "N") ? v : 100;
}
int main(void)
{
    return pick(BOTH(N));
}
