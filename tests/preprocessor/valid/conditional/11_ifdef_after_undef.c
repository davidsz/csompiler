// #undef makes #ifdef false again.
#define X
#undef X
int main(void)
{
#ifdef X
    return 100;
#else
    return 11;
#endif
}
