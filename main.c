#include "block_header.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    //init the heap
    if (mm_init() == -1) {
        fprintf(stderr, "mm_init() error\n");
        exit(1);
    }

    printf("%d\n", CHUNKSIZE / WSIZE);
}