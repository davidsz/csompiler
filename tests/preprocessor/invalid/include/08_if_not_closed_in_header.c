// Must be rejected: a conditional must end in the file where it starts (C17 6.10.1p6).
#include "headers/unterminated_if.h"
#endif
int main(void)
{
    return 0;
}
