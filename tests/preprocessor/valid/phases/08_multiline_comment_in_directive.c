// Phase 3: a block comment that spans lines does not end the directive.
#define VALUE 2 /* this comment
                   spans several
                   lines */ * 3
int main(void)
{
    return VALUE;
}
