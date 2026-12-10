// ## can attach a suffix to a number.
#define LONG(n) n##L
int main(void)
{
    return (int)sizeof(LONG(10)) + 5; // 8 + 5
}
