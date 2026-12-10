// A macro can be redefined many times; each use sees the current one.
int main(void)
{
    int sum = 0;
#define V 1
    sum = sum + V;
#undef V
#define V 2
    sum = sum + V;
#undef V
#define V 4
    sum = sum + V;
    return sum; // 7
}
