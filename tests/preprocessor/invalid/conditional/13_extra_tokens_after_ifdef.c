// Must be rejected: extra tokens after the #ifdef name.
#ifdef A B
#endif
int main(void)
{
    return 0;
}
