// #undef removes a definition, so the name becomes an ordinary identifier.
#define X 1
#undef X
int main(void)
{
    int X = 9;
    return X;
}
