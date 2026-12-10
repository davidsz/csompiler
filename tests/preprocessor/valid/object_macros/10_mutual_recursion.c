// Indirect self-reference: a -> b -> a stops, and so does b -> a -> b.
#define a b
#define b a
int main(void)
{
    int a = 2;
    int b = 3;
    return a * 10 + b; // 23
}
