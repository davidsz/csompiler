// The #line operands can come from macro expansion.
#define NEW_LINE 200
int main(void)
{
#line NEW_LINE
    return __LINE__ - 197; // 3
}
