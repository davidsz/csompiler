// A macro body may name a macro that is only defined later: expansion
// happens at the point of use, not at the point of definition.
#define A B
#define B 5
int main(void)
{
    return A;
}
