// A macro invocation may span several lines; newlines act as whitespace.
#define SUM3(a, b, c) ((a) + (b) + (c))
int main(void)
{
    return SUM3(
        1,
        2,
        3
    );
}
