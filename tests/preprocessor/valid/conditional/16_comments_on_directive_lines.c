// Comments are allowed on conditional directive lines.
int main(void)
{
#if 0 /* disabled */
    return 100;
#else // enabled
    return 16;
#endif /* end */
}
