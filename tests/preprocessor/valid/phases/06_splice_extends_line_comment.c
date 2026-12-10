// Phase 2 happens before comment removal: a line comment ending with a
// backslash also comments out the next line.
int main(void)
{
    int x = 5;
    // this comment continues \
    x = 9;
    return x;
}
