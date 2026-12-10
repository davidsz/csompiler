// Several ## operators in one body.
#define CAT3(a, b, c) a##b##c
int main(void)
{
    int abc = 11;
    return CAT3(a, b, c);
}
