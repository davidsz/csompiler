// Function-like macro with a single parameter.
#define SQUARE(x) ((x) * (x))
int main(void)
{
    return SQUARE(3) + SQUARE(1 + 1); // 9 + 4
}
