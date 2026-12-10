// Arguments are split at commas before they are macro-expanded, so a
// macro that expands to "3, 4" still counts as one argument.
int add(int a, int b)
{
    return a + b;
}
#define PAIR 3, 4
#define FIRST(a, b) a
int main(void)
{
    return add(FIRST(PAIR, 0)); // FIRST gets "PAIR" and "0" -> add(3, 4)
}
