// defined works on function-like macros without invoking them.
#define F(x) x
int main(void)
{
#if defined(F) && defined F
    return 19;
#else
    return 100;
#endif
}
