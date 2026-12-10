// Must be rejected: ## cannot be at the start of a replacement list (C17 6.10.3.3p1).
#define F(x) ## x
int main(void)
{
    return 0;
}
