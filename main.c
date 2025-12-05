#include "header_files/dynamic_allocator.h"
#include<stdio.h>

int main()
{
    mmalloc(5);
    test();
    printf("Main function working\n");
    return 0;
}