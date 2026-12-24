#include <sys/mman.h>
#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct alloc_block alloc_block;

struct alloc_block {
    alloc_block* next;
    size_t size;
    bool free;
};

#define CHUNK_MIN (64 * 1024)
static alloc_block* head = NULL;

// find a free block that can hold within it the size requested + a block header
alloc_block* find_free_block(size_t size){
    for (alloc_block* ptr = head; ptr != NULL; ptr = ptr->next){
        if (ptr->free && ptr->size > size + sizeof(alloc_block)) // TODO check for splits that would cause the second block to be unusably small
            return ptr;
    }
    return NULL;
}

void* new_chunk(size_t size){
    size_t req;
    if (size > CHUNK_MIN) req = size;
    else req = CHUNK_MIN;
    return mmap(NULL, req, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
}

void* my_malloc(size_t size){
    // if no free block can spare the size, mmap a chunk
    alloc_block* found = find_free_block(size); 
    if (!found) {
        // TODO request space if no free block found, put a alloc_block there
        void* chunk = new_chunk(size); 
    } else {
        // create new block after allocated space
        alloc_block* rest = (alloc_block*)((char*)found + sizeof(alloc_block) + size);
        rest->next = found->next;
        rest->size = found->size - size - sizeof(alloc_block);
        rest->free = true;
        found->next = rest;
        found->size = size;
        found->free = false;
        return (char*)found + sizeof(alloc_block);
    }
}

int main(){ return 0;}
