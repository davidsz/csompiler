// Must be rejected: the macro used as header name expands to nothing.
#define NOTHING
#include NOTHING
int main(void)
{
    return 0;
}
