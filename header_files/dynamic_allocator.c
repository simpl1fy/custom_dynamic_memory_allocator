#include <stdio.h>
#include "dynamic_allocator.h"
#include <unistd.h>
#include <stddef.h>

#define ALIGN8(x) (((((x)- 1)>> 3)<< 3) + 8)        // align to multiple of 8 bytes

// Block header / Linked List node for the allocated memory blocks11
typedef struct BlockHeader // current size - 16 bytes
{
    int size;
    int free;
    struct BlockHeader* next;  // next block address
} block;

static block* head = NULL;

#define BLOCK_SIZE sizeof(block)

static block* find_free_block(size_t size)
{
    block* curr = head;
    while(curr)
    {
        if(curr->free && curr->size>=size) return curr;
        curr = curr->next;
    }
    return NULL;
}

static block* request_memory(size_t size)
{
    void* mem = sbrk(size + BLOCK_SIZE);
    if(mem == (void*) -1) return NULL;

    block* new_block = (block*) mem;
    new_block->size = size;
    new_block->free = 0;
    
    if(!head) head = new_block;
    else 
    {
        block* last = head;
        while(last->next) last = last->next;
        last->next = new_block;
    }

    return new_block;
}

static void split_block(block* blk, size_t size)
{
    if(blk->size - size <= BLOCK_SIZE + 8) return;

    block* new_blk = (block*)((char*) blk + BLOCK_SIZE + size);
    new_blk->size = blk->size - size - BLOCK_SIZE;
    new_blk->free = 1;
    new_blk->next = blk->next;

    blk->size = size;
    blk->next = new_blk;
}

void *mmalloc(int size)
{
    if(size <= 0) return NULL;

    size_t aligned = ALIGN8(size);

    block* blk = find_free_block(aligned);
    if(blk)
    {
        blk->free = 0;
        split_block(blk, aligned);
        return (char*) blk + BLOCK_SIZE;
    }

    blk = request_memory(aligned);
    if(!blk) return NULL;

    return (char*)blk + BLOCK_SIZE;
}

void test()
{
    printf("Hello from the test function! Declared in dynamic_allocator header file\n");
}