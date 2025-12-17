/* ===== Implicit Free List Allocator: Skeleton ===== */
#ifndef BLOCK_HEADER_H
#define BLOCK_HEADER_H

#include <stddef.h>
#include <stdint.h>

/* Makeshift heap */
#define HEAP_MAX (1 << 20)
#define CHUNKSIZE (1 << 8)

static char heap[HEAP_MAX];
static size_t heap_size = 0;
static void *heap_listp = NULL;

void *mem_sbrk(int incr);
/* ---- Macros ---- */
#define WSIZE 8  /* Word size (bytes) */
#define DSIZE 16 /* Doubleword alignment */
#define HSIZE WSIZE /* Header size */
#define FSIZE WSIZE /* Footer size */
#define ALIGN(size) (((size) + (DSIZE - 1)) & ~0xF)

#define PACK(size, prev_alloc, alloc)   ( (size) | (prev_alloc << 1) | (alloc) )

#define GET(p)                          (*(uint64_t *)(p))
#define PUT(p, val)                     (*(uint64_t *)(p) = (val))

#define GET_SIZE(p)                     (GET(p) & ~0x7ULL)
#define GET_ALLOC(p)                    (GET(p) & 0x1ULL)
#define GET_PREV_ALLOC(p)               ((GET(p) >> 1) & 0x1ULL)

/* ---- Block pointer utilities ---- */

void *headerp(void *bp); 
void *footerp(void *bp); 

void *next_blkp(void *bp); 
void *prev_blkp(void *bp); 

/* ---- Core allocator routines ---- */

int mm_init(void); /* initialize heap */

void *extend_heap(size_t words); /* extend heap by N words */

void *coalesce(void *bp); /* merge with adjacent free blocks */

void place(void *bp, size_t asize); /* allocate part/all of free block */

void *find_fit(size_t asize); /* implicit first-fit search */

/* ---- Public API ---- */

void *mm_malloc(size_t size);             /* allocate */
void mm_free(void *ptr);                  /* free */
void *mm_realloc(void *ptr, size_t size); /* realloc */

/* ---- Optional debugging helpers ---- */

void mm_checkheap(int verbose); /* heap consistency checker */

#endif