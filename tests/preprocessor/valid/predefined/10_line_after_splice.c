// Line numbers count physical lines, including spliced ones.
int main(void)
{
    int a = 1 + \
            2;
    return __LINE__ + a;
}
