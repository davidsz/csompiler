// Variadic macros can pick out one argument.
#define SECOND(a, b, ...) b
int main(void)
{
    return SECOND(1, 3, 5, 7, 9);
}
