// Phase 3: commas and parentheses inside comments in macro arguments
// are not argument separators.
#define FIRST(x) (x)
int main(void)
{
    return FIRST(5 /* , 6) */ + 1);
}
