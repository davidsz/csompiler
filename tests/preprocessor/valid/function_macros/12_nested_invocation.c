// A macro invocation can appear inside its own argument.
#define INC(x) ((x) + 1)
int main(void)
{
    return INC(INC(INC(1))); // 4
}
