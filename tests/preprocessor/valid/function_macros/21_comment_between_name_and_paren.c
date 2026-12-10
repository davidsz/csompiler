// A comment between the macro name and '(' is just whitespace.
#define DOUBLE(x) ((x) * 2)
int main(void)
{
    return DOUBLE /* comment */ (10);
}
