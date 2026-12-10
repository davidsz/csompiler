// A _Pragma operator in the middle of a statement is removed.
#define VALUE _Pragma("custom") 6
int main(void)
{
    return VALUE;
}
