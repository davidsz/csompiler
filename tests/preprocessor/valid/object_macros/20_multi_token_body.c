// A replacement list can contain any tokens, including declarations.
#define DECLARE_AND_INIT int value = 6; value = value * 3;
int main(void)
{
    DECLARE_AND_INIT
    return value;
}
