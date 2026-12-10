// #include and #error in a skipped group must not run.
int main(void)
{
#if 0
#include <this_header_does_not_exist.h>
#error this must not be reported
#endif
    return 17;
}
