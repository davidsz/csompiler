// Whitespace between the name and '(' makes the macro object-like.
#define ID (5) + 1
int main(void)
{
    return ID; // (5) + 1 = 6
}
