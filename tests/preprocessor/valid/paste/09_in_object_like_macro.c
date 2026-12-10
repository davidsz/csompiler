// ## also works in an object-like macro.
#define V x ## 1
int main(void)
{
    int x1 = 9;
    return V;
}
