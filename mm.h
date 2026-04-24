
#ifndef MM_H
#define MM_H

#include <stddef.h>

/*
 * mm_init - Initialize the malloc package.
 */
int mm_init(void);

/*
 * mm_malloc - Allocate a block with at least size bytes of payload.
 */
void *mm_malloc(size_t size);

/*
 * mm_free - Free a block.
 */
void mm_free(void *ptr);

/*
 * mm_realloc - Change the size of the block.
 */
void *mm_realloc(void *ptr, size_t size);

/*
 * mm_calloc - Allocate and zero-initialize array.
 */
void *mm_calloc(size_t nmemb, size_t size);

/*
 * mm_checkheap - Check the heap for consistency.
 */
void mm_checkheap(void);

#endif /* MM_H */
