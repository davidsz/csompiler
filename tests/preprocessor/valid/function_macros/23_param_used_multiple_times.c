// A parameter used several times is substituted several times.
#define TRIPLE(x) ((x) + (x) + (x))
int main(void)
{
    return TRIPLE(5);
}
