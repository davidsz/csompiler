// __FILE__ is the name of the source file as it was given to the compiler.
// (The test runner passes the bare file name.)
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

int main(void)
{
    return str_eq(__FILE__, "03_file.c") ? 3 : 100;
}
