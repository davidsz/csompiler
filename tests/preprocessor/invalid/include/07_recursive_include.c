// Must be rejected: a header that includes itself forever.
#include "headers/recursive.h"
int main(void)
{
    return 0;
}
