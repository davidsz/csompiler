// Must be rejected: only the taken branch is compiled, and it has an error.
#define MODE 1
#if MODE == 1
int main(void) { return undeclared_name; }
#else
int main(void) { return 0; }
#endif
int unused(void)
int main(void)
{
    return 0;
}
