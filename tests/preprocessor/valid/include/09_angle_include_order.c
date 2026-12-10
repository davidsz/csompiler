// -I directories are searched in command-line order: the first match wins.
// ARGS: -Isys -Isys2
#include <order.h>
int main(void)
{
    return ORDER * 10; // 10 (sys/order.h), not 20 (sys2/order.h)
}
