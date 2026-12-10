// The result of an expansion is rescanned for more macro names.
#define A B + 1
#define B C * 2
#define C 3
int main(void)
{
    return A; // 3 * 2 + 1
}
