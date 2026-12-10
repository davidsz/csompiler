// A macro can expand to a <...> header name.
// ARGS: -Isys
#define SYSHEADER <sysdefs.h>
#include SYSHEADER
int main(void)
{
    return SYSVAL + 1;
}
