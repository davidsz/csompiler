// __LINE__ in a macro body gives the line where the macro is used.
#define WHERE __LINE__
int main(void)
{
    int a = WHERE;

    int b = WHERE;
    return a * 10 + b;
}
