// Function-like macro with an empty parameter list.
#define SEVEN() 7
int main(void)
{
    return SEVEN() + SEVEN( ); // 14
}
