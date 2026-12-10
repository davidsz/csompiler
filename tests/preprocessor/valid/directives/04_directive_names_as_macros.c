// Directive names are not reserved: they can be macro names.
#define define 1
#define include 2
#define line 1
#define pragma 0
int main(void)
{
    return define + include + line + pragma; // 4
}
