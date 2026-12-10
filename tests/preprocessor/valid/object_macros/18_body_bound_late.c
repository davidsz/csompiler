// The body is expanded at use, so it sees the current definition of A.
#define A 1
#define B A
#undef A
#define A 2
int main(void)
{
    return B; // 2
}
