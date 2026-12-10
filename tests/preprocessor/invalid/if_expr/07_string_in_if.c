// Must be rejected: string literals are not allowed in #if.
#if "string"
#endif
int main(void)
{
    return 0;
}
