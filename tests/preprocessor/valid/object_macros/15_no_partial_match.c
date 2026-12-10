// Only whole identifiers are replaced: X does not affect XY or Y_X.
#define X 1
int main(void)
{
    int XY = 4;
    int Y_X = 5;
    return XY * 10 + Y_X + X; // 46
}
