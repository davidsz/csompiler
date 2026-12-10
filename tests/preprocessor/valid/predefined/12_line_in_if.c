// __LINE__ can be used in #if.
int main(void)
{
#if __LINE__ == 5
    return 12;
#else
    return 100;
#endif
}
