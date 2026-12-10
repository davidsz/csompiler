// If the first -I directory has no match, the next one is searched.
// ARGS: -Isys -Isys2
#include <only_in_sys2.h>
int main(void)
{
    return ONLY2;
}
