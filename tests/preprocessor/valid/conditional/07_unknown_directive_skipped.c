// Unknown directives inside a skipped group are ignored.
int main(void)
{
#if 0
#frobnicate everything
#warning_this_is_not_a_directive
#endif
    return 7;
}
