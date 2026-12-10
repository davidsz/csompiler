// The predefined macros count as defined.
int main(void)
{
#if defined(__LINE__) && defined(__FILE__) && defined(__DATE__) && defined(__TIME__) && defined(__STDC__)
    return 9;
#else
    return 100;
#endif
}
