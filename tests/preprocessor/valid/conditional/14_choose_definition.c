// Conditionals choose between macro definitions.
#define BIG
#ifdef BIG
#  define SIZE 14
#else
#  define SIZE 1
#endif
int main(void)
{
    return SIZE;
}
