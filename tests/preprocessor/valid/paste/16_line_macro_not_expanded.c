// __LINE__ is not expanded when it is an operand of ##.
#define CAT_LINE(a) a ## __LINE__
int main(void)
{
    int x__LINE__ = 16;
    return CAT_LINE(x);
}
