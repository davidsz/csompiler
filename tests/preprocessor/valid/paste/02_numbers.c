// ## can join two numbers into one.
#define CAT(a, b) a##b
int main(void)
{
    return CAT(1, 2) + CAT(3, 0); // 12 + 30
}
