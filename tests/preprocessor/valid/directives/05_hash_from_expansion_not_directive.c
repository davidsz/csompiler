// A '#' produced by macro expansion never starts a directive, and a
// directive must start the line: #define here is defined by the real
// directive below, not by the text in the string.
#define HASH_DEFINE "# define X 100"
#define X 5
int main(void)
{
    char *s = HASH_DEFINE;
    return s[0] == '#' ? X : 100;
}
