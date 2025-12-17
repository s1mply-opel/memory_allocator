#include "block_header.h"


void *headerp(void *bp) {
    return (void *)((unsigned char*)(bp) - HSIZE); 
}

void *footerp(void *bp) {
    void *header_addr = headerp(bp);
    size_t block_size = GET(header_addr) & (~0x7ULL);
    return (void *)((unsigned char*)(header_addr) + block_size - FSIZE);
}

void *next_blkp(void *bp) {
    void *header_addr = headerp(bp);
    size_t block_size = GET(header_addr) & (~0x7ULL);
    return (void *)((unsigned char*)(header_addr) + block_size + HSIZE);
}

void *prev_blkp(void *bp) {
    void *header_addr = headerp(bp);
    void *prev_footer_addr = ((unsigned char*) header_addr - FSIZE);
    size_t prev_block_size = GET(prev_footer_addr) & (~0x7ULL);
    return (void *)((unsigned char*)(header_addr) - prev_block_size + HSIZE);
}

void *mem_sbrk(int incr) {
    if (incr < 0 || heap_size + incr > HEAP_MAX) {
        return (void *) -1;
    }
    
    void *old = heap + heap_size;
    heap_size += incr;
    return old;
}

void *extend_heap(size_t words) {
    size_t size = (words % 2) ? (words + 1) * WSIZE : words * WSIZE;

    void *hdr = mem_sbrk(size);
    if (hdr == (void *) -1)
        return NULL;

    /* initialize free block header/footer (hdr is header addr) */
    PUT(hdr, PACK(size, GET_PREV_ALLOC(hdr), 0));                     // header
    PUT((unsigned char *)hdr + size - FSIZE, PACK(size, GET_PREV_ALLOC(hdr), 0)); // footer

    /* new epilogue header placed immediately after this free block */
    PUT((unsigned char *)hdr + size, PACK(0, 0, 1)); // epilogue: size 0, prev_alloc = 0, alloc = 1

    /* return payload pointer for the new free block */
    return (unsigned char *)hdr + HSIZE;
}

int mm_init(void) {
    /* allocate space for: prologue header, prologue footer, epilogue header */
    void *start = mem_sbrk(3 * WSIZE);
    if (start == (void *) -1) return -1;

    /* prologue: size = DSIZE (16), alloc = 1, prev_alloc = 1 */
    PUT(start, PACK(DSIZE, 1, 1));   // prologue header
    PUT((unsigned char*)start + WSIZE, PACK(DSIZE, 1, 1));   // prologue footer

    /* epilogue: size = 0, alloc = 1, prev_alloc = 1 (prologue is allocated) */
    PUT((unsigned char*)start + 2*WSIZE, PACK(0, 1, 1)); // epilogue header

    /* heap_listp: point to prologue's payload (convention) */
    heap_listp = (unsigned char*)start + WSIZE;

    /* extend the heap with an initial free block */
    if (extend_heap(CHUNKSIZE / WSIZE) == NULL) {
        return -1;
    }

    return 0;
}

//not tested yet.
void *coalesce(void *bp) {
    //the goal is merge with adjacent free blocks, meaning *bp is pointing at payload of current block
    //so we need to check prev and next block.
    //check prev if free? if free then merge, continue until see not free
    //check next if free? if free then merge, continue untill see not free
    
    void *ret_bp;

    // check if current block is alloc-ed, if so return bp
    if (GET_ALLOC(headerp(bp)))  {
        return bp;
    }

    //check for prev
    void *curr_block = bp;
    while (1) {
        //if prev_block is free
        if (GET_PREV_ALLOC(headerp(curr_block)) == 0) {
            size_t sz = GET_SIZE(prev_blkp(curr_block)); //get prev_block size
            PUT(footerp(curr_block), PACK(GET_SIZE(headerp(curr_block)) + sz, 0, 0)); //add size info to footer
            curr_block = prev_blkp(curr_block); //move to prev block and repeat
        } else {
            void *footer_block = footerp(bp);
            PUT(headerp(curr_block), PACK(GET_SIZE(footer_block), 1, 0));
            ret_bp = curr_block;
            break;
        }
    }

    //check for next
    curr_block = bp;
    while (1) {
        if(GET_ALLOC(next_blkp(curr_block)) == 0) {
            size_t sz = GET_SIZE(next_blkp(curr_block));
            PUT(headerp(ret_bp), PACK(GET_SIZE(headerp(ret_bp)) + sz, 1, 0));
            curr_block = next_blkp(curr_block);
        } else {
            PUT(footerp(curr_block), PACK(GET_SIZE(headerp(ret_bp)), 1,  0));
            break;
        }
    }

    return ret_bp;
}

void place(void *bp, size_t asize) {

}
//can be simple or very much compilcated, this is pretty much the crux of the problem.
//v1. first-fit approach
void *find_fit(size_t asize) {
    void *bp = next_blkp(heap_listp);

    while (GET_SIZE(headerp(bp)) != 0) {
        if (GET_ALLOC(headerp(bp)) == 0 && GET_SIZE(headerp(bp)) > asize) {
            return bp;
        } 
        bp = next_blkp(bp);
    }

    return ((void*) -1);
}

//ptr is point at payload
void mm_free(void *ptr) {
    //just set header + footer alloc to be zero
    void *header, *footer;
    header = headerp(ptr);
    footer = footerp(ptr);

    PUT(header, PACK(GET_SIZE(header), GET_PREV_ALLOC(header), 0));
    PUT(footer, PACK(GET_SIZE(header), GET_PREV_ALLOC(header), 0));
}

void *mm_malloc(size_t size) {
    size_t asize = ALIGN(size);
    void *new_block = find_fit(asize);
    
    if(new_block == (void *)(-1)) {
        return (void *)(-1);
    }

    PUT((unsigned char *) new_block - WSIZE, PACK(size, 0, 1)); //header
    PUT((unsigned char *) new_block + size - WSIZE, PACK(size, 0, 1)); //footer

    return new_block;
}