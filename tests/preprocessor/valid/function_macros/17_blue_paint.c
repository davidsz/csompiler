// A name that is not replaced because it is inside its own expansion is
// "painted blue" and stays unexpanded, even when '(' follows later
// (C17 6.10.3.4p2).
int foo(int a)
{
    return a * 10;
}
#define bar 5 +
#define foo(x) bar x
int main(void)
{
    return foo(foo) (2); // bar foo (2) -> 5 + foo(2) = 25
}
