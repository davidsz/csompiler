// Lines after #line keep counting from the new number.
int main(void)
{
#line 10
    int a = __LINE__;
    int b = 0;

    b = __LINE__;
    return a + b; // 10 + 13
}
