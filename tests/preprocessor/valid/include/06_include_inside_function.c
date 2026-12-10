// #include can appear inside a function body and be repeated.
int main(void)
{
    int x = 0;
#include "headers/increment.h"
#include "headers/increment.h"
#include "headers/increment.h"
    return x;
}
