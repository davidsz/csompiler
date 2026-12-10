// The two-level trick pastes the expanded values.
#define N 9
#define CAT(a, b) a##b
#define XCAT(a, b) CAT(a, b)
int main(void)
{
    return XCAT(N, 1) % 256; // 91
}
