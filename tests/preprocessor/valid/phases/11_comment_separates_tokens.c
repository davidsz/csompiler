// Phase 3: a comment separates tokens, so a/**/b is two tokens.
#define a 3 +
int main(void)
{
    int b = 4;
    return a/**/b; // 3 + 4
}
