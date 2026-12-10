// Trigraphs: ??/ becomes '\', which then forms a line splice.
#define VALUE 1 + ??/
    2
int main(void)
{
    return VALUE * 10; // 1 + 2 * 10 = 21
}
