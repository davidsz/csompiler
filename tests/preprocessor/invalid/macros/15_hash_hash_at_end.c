// Must be rejected: ## cannot be at the end of a replacement list (C17 6.10.3.3p1).
#define X a ##
int main(void)
{
    return 0;
}
