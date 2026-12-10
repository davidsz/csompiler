// Must be rejected: #error in a taken conditional branch.
#define CONFIG 2
#if CONFIG == 2
#error unsupported config
#endif
int main(void)
{
    return 0;
}
