// #pragma once applies to the file even when it is reached through
// another header.
#define ONCE_COUNT_BASE 16
#include "headers/once_target.h"
#include "headers/once_target_link.h"
int main(void)
{
    return ONCE_COUNT + once_counter_fn(); // 17 + 1
}
