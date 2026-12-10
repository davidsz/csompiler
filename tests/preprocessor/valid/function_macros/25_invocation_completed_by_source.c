// An expansion may end with "NAME(" and take the rest of its arguments
// from the source that follows.
#define INC(x) ((x) + 1)
#define OPEN INC(
int main(void)
{
    return OPEN 24);
}
