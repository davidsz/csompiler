// Keywords are just identifiers in #if, so they count as 0.

int main(void)
{
#if int == 0 && (return + 1) == 1
    return 16;
#else
    return 100;
#endif
}
