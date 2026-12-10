// A parameter does not have to be used in the body.
#define FIRST(a, b) (a)
int main(void)
{
    return FIRST(22, undefined_identifier);
}
