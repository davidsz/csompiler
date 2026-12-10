// Must be rejected: <...> does not search the including file's directory
// (local_only.h exists next to this file, but no -I is given).
#include <local_only.h>
int main(void)
{
    return LOCAL_ONLY;
}
