// A nested "..." include is searched relative to the header that contains
// it (headers/nested_inner.h defines 5; ./nested_inner.h defines 99).
#include "headers/nested_outer.h"
int main(void)
{
    return OUTER; // 6
}
