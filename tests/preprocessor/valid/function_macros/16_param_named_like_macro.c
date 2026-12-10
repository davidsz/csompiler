// A parameter can have the same name as the macro itself.
#define F(F) ((F) + 1)
int main(void)
{
    return F(2);
}
