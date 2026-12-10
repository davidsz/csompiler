// Must be rejected: extra tokens after #endif.
#if 1
#endif garbage
int main(void)
{
    return 0;
}
