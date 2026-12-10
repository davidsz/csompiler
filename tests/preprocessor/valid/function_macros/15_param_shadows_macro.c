// A parameter name hides a macro of the same name in the body.
#define x 100
#define TWICE(x) ((x) * 2)
int main(void)
{
    return TWICE(3); // 6
}
