// Must be rejected: the macro is undefined, so the identifier is undeclared afterwards.
#define LIMIT 3
#undef LIMIT
int main(void)
{
    return LIMIT;
}
