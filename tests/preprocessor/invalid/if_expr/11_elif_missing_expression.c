// Must be rejected: #elif with no expression when it must be evaluated.
#if 0
#elif
#endif
int main(void)
{
    return 0;
}
