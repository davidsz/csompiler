// A header that does not end with a newline still works, and does not
// join its last line with the next line of the including file.
#include "headers/no_newline.h"
#define AFTER 2
int main(void)
{
    return NO_NEWLINE + AFTER;
}
