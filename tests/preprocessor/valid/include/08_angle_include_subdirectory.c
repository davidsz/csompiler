// #include <dir/file> with a subdirectory under an -I directory.
// ARGS: -Isys
#include <sub/deep.h>
int main(void)
{
    return DEEP;
}
