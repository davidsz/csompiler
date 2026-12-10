// __LINE__ in a header counts lines of the header, and the main file's
// line numbers continue correctly after the #include.
#include "headers/line.h"
int main(void)
{
    return header_line() * 10 + __LINE__; // 5 * 10 + 7
}
