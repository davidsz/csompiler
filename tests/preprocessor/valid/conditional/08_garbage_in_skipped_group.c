// A skipped group may contain text that is not valid C.
int main(void)
{
#if 0
    this is not C code @ $ ` at all
    #define X )(][
#endif
    return 8;
}
