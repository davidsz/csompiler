// Must be rejected: __VA_ARGS__ outside any macro definition (C17 6.10.3p5).

int main(void)
{
    int __VA_ARGS__ = 1;
    return 0;
}
