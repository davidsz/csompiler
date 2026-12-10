// After #undef, a name can be redefined with a different body.
#define X 1
#undef X
#define X 2
int main(void)
{
    return X;
}
