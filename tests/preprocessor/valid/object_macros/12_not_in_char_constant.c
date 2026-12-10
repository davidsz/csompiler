// Macros are not expanded inside character constants.
#define X 5
int main(void)
{
    return 'X' == 88 ? 12 : X;
}
