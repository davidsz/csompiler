// A macro may expand to a keyword or to a whole statement.
#define RET return
#define BODY RET 13;
int main(void)
{
    BODY
}
