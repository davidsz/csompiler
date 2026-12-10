// Function-like macro with two parameters.
#define SUB(a, b) ((a) - (b))
int main(void)
{
    return SUB(10, 3) * 2; // 14
}
