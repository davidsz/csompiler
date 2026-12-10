// _Pragma can be produced by macro expansion, which #pragma cannot.
#define DO_PRAGMA(x) _Pragma(#x)
DO_PRAGMA(custom pragma from macro)
int main(void)
{
    return 4;
}
