// Empty arguments are allowed (C99/C17) and substitute to nothing.
#define ADD(a, b) a + b
#define ID(x) x 5
int main(void)
{
    return 10 ADD(, 3) + ID(); // 10 + 3 + 5
}
