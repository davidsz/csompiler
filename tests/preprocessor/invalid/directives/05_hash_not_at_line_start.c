// Must be rejected: "# define" after other tokens is not a directive, so X stays undefined
// (C17 6.10.3.5 EXAMPLE 7 style: EMPTY # define).
#define EMPTY
EMPTY # define X 1
int main(void)
{
    return X;
}
