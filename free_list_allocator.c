#include <stdio.h>
#include <stddef.h>

#define HEAP_SIZE (1024 * 1024)

static unsigned char heap[HEAP_SIZE];

typedef struct block {
    size_t size;
    int free;
    struct block* next;
} block;

static block *free_list = NULL;

void init_allocator() {
    free_list = (block*) heap;
    free_list->size = HEAP_SIZE - sizeof(block);
    free_list->free = 1;
    free_list->next = NULL;
}

void* custom_malloc(size_t n) {
    block* curr = free_list;

    while (curr) {
        if (curr->free && curr->size >= n) {
            curr->free = 0;
            return (void*)((unsigned char*) curr + sizeof(block));
        }
        curr = curr->next;
    }
    return NULL;
}

void custom_free(void *ptr) {
    if(!ptr) return;
    
    block* header = (block*)((unsigned char*) ptr - sizeof(block));
    header->free = 1;
}

int main() {
    init_allocator();

    void* a = custom_malloc(100);
    void* b = custom_malloc(200);

    // custom_free(a);

    void* c = custom_malloc(50); // should reuse a's space

    printf("a=%p b=%p c=%p\n", a, b, c);
}