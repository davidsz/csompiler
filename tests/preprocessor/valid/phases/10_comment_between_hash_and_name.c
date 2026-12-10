// Phase 3: comments are removed before directives are recognized, so
// a comment may separate '#' from the directive name.
/* leading comment */ # /* between */ define VALUE 11
int main(void)
{
    return VALUE;
}
