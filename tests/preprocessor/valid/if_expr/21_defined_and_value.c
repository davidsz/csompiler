// The common "defined X && X > n" pattern.
#define LEVEL 5
int main(void)
{
#if defined LEVEL && LEVEL > 3 && !(defined OTHER && OTHER > 3)
    return 21;
#else
    return 100;
#endif
}
