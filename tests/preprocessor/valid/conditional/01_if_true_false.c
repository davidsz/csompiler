// #if with constant true and false conditions.
int main(void)
{
    int x = 0;
#if 1
    x = x + 1;
#endif
#if 0
    x = x + 100;
#endif
    return x;
}
