// Only the last token of the left argument and the first token of the
// right argument are pasted.
#define CAT(a, b) a##b
int main(void)
{
    int xy = 4;
    return CAT(1 + x, y * 5); // 1 + xy * 5 = 21
}
