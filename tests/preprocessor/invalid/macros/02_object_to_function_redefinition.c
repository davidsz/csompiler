// Must be rejected: redefining an object-like macro as function-like.
#define X 1
#define X(a) a
int main(void)
{
    return X(1);
}
