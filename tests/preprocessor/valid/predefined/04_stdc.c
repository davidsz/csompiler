// __STDC__ is 1 for a conforming implementation.
int main(void)
{
#if defined(__STDC__) && __STDC__ == 1
    return __STDC__ + 3;
#else
    return 100;
#endif
}
