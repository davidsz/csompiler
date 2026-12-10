// Lines inside a multi-line block comment still count.
int main(void)
{
    /*
     * several
     * lines
     */
    return __LINE__;
}
