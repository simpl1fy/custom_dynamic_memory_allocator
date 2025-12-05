#include <stdio.h>
#include "dynamic_allocator.h"

void mmalloc(int size)
{
    printf("This is mmalloc function = %d\n", size);
}

void test()
{
    printf("Hello from the test function! Declared in dynamic_allocator header file\n");
}