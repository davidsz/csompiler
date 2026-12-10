// The '(' may be on the line after the macro name.
#define DOUBLE(x) ((x) * 2)
int main(void)
{
    return DOUBLE
           (6);
}
