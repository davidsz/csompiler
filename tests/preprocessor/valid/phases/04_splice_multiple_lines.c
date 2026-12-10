// Phase 2: several consecutive line splices in one macro definition.
#define SUM \
    10 + \
    20 + \
    30
int main(void)
{
    return SUM;
}
