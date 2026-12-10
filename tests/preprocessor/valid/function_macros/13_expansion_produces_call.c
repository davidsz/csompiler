// An expansion that yields a function-like macro name followed by '('
// from the rest of the source is expanded on rescan.
#define DOUBLE(x) ((x) * 2)
#define OP DOUBLE
int main(void)
{
    return OP(7); // 14
}
