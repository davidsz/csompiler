// #include "file" falls back to the -I directories when the file is not
// found next to the including file.
// ARGS: -Isys
#include "sysdefs.h"
int main(void)
{
    return SYSVAL - 1;
}
