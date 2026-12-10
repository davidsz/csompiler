// #include <file> searches the -I directories.
// ARGS: -Isys
#include <sysdefs.h>
int main(void)
{
    return SYSVAL;
}
