#define HEAP_SIZE 1024*1024

#include <stdio.h>

static unsigned char heap[HEAP_SIZE];
static size_t bump_offset = 0;

void* bump_alloc(size_t n) {
    if (bump_offset + n > HEAP_SIZE) return NULL;

    void* ptr = heap + bump_offset;
    bump_offset += n;
    return ptr;
}