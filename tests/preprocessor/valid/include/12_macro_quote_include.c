// The include name can come from a macro (C17 6.10.2p4).
#define HEADER "headers/value.h"
#include HEADER
int main(void)
{
    return VALUE + 1;
}
