// Unary operators: -, +, ~, !.

int main(void)
{
#if -3 + 5 == 2 && +4 == 4 && ~0 == -1 && !5 == 0 && !!5 == 1
    return 9;
#else
    return 100;
#endif
}
