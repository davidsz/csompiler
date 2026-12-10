// Must be rejected: extra tokens after the #line file name.
#line 10 "file.c" extra
int main(void)
{
    return 0;
}
