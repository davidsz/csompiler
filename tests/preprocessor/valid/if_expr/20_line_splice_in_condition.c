// A condition can continue over a line splice.

int main(void)
{
#if 1 + \
    2 == 3
    return 20;
#else
    return 100;
#endif
}
