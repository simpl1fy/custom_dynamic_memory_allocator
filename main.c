#include "header_files/dynamic_allocator.h"
#include<stdio.h>

int main()
{
    int n;
    printf("How much size do you want to allocate?: ");
    scanf("%d", &n);
    void* p = mmalloc(5);
    printf("%p\n", p);
    test();
    printf("Main function working\n");
    return 0;
}