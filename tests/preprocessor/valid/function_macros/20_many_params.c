// A macro with many parameters, each used in a different position.
#define POLY(a, b, c, d, e) (a * 10000 + b * 1000 + c * 100 + d * 10 + e)
int main(void)
{
    return POLY(0, 0, 1, 2, 3) % 256; // 123
}
