// Must be rejected: an #endif in a header cannot close an #if of the including file.
#if 1
#include "headers/stray_endif.h"
int main(void)
{
    return 0;
}
