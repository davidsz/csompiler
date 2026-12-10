// __FILE__ inside an included header names the header.
static int str_eq(char *a, char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

#include "headers/file_name.h"
int main(void)
{
    char *name = header_file_name();
    int len = 0;
    while (name[len])
        len++;
    // ends with "file_name.h", and the main file is still 14_file_in_header.c
    return (name[len - 1] == 'h') * 10 + str_eq(__FILE__, "14_file_in_header.c") * 4;
}
