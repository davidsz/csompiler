// Function-like macros are expanded in #if.
#define MAX(a, b) ((a) > (b) ? (a) : (b))
int main(void)
{
#if MAX(2, 5) == 5
    return 5;
#else
    return 100;
#endif
}
