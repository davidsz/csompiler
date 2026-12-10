// #pragma once stops a second inclusion (common extension, not C17).
#include "headers/once.h"
#include "headers/once.h"
int main(void)
{
    return once_value();
}
