// __VA_ARGS__ can be forwarded to another macro, which then gets the
// arguments separately.
#define SUB(a, b) ((a) - (b))
#define APPLY(m, ...) m(__VA_ARGS__)
int main(void)
{
    return APPLY(SUB, 10, 2);
}
