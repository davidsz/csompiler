// defined NAME and defined(NAME) both work.
#define X
int main(void)
{
#if defined X && defined(X) && defined ( X ) && !defined Y && !defined(Y)
    return 2;
#else
    return 100;
#endif
}
