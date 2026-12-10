// H() expands to G, which takes its arguments from the following tokens.
#define G(x) ((x) + 1)
#define H() G
int main(void)
{
    return H()(4); // 5
}
