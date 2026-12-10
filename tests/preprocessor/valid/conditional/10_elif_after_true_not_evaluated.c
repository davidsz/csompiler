// After a true group, later #elif conditions are not evaluated, so
// they may contain things that would be errors.
int main(void)
{
#if 1
    return 10;
#elif 1 / 0
    return 100;
#endif
}
