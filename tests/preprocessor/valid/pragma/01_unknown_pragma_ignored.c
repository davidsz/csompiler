// An unknown #pragma is ignored.
#pragma my_custom_pragma with some tokens
int main(void)
{
#pragma another one
    return 1;
}
