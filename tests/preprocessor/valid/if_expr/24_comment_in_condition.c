// Comments inside the condition are whitespace.

int main(void)
{
#if 1 /* + 5 */ == 1 // trailing
    return 24;
#else
    return 100;
#endif
}
