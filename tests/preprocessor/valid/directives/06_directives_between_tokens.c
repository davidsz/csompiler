// A directive may appear between the tokens of one statement.
int main(void)
{
    int x = 1 +
#define SIX 6
    SIX
#undef SIX
    ;
    return x;
}
