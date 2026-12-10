// Macros defined in a header stay defined after it, and macros defined
// before the include are visible inside it.
#define VALUE_SCALE 2
#include "headers/value.h"
#ifndef VALUE
#error VALUE should be defined
#endif
int main(void)
{
    return VALUE * VALUE_SCALE; // 42
}
