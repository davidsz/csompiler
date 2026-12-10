// __LINE__ inside a macro argument, on its own line.
#define ID(x) x
int main(void)
{
    return ID(
        __LINE__
    );
}
