

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "memlib.h"

/* private variables */
static char *mem_start_brk;  /* points to first byte of heap */
static char *mem_brk;        /* points to last byte of heap + 1 */
static char *mem_max_addr;   /* largest legal heap address + 1 */

/* 
 * mem_init - initialize the memory system model
 */
void mem_init(void)
{
    /* Initialize heap pointers - will be allocated on first mem_sbrk call */
    mem_start_brk = NULL;
    mem_brk = NULL;
    mem_max_addr = NULL;
}

/* 
 * mem_sbrk - simple model of the sbrk system call
 *    extends the heap by incr bytes and returns a pointer to the 
 *    start of the new area. However, if the heap is already
 *    about to exceed the top of the address space, then we fail
 *    and return -1.
 */
void *mem_sbrk(int incr) 
{
    char *old_brk;

    /* Initialize heap on first call */
    if (mem_start_brk == NULL) {
        mem_start_brk = (char *)sbrk(MAX_HEAP);
        if (mem_start_brk == (char *)-1) {
            errno = ENOMEM;
            fprintf(stderr, "ERROR: mem_sbrk failed. Cannot initialize heap...\n");
            return (void *)-1;
        }
        mem_brk = mem_start_brk;
        mem_max_addr = mem_start_brk + MAX_HEAP;
    }

    old_brk = mem_brk;

    if ( (incr < 0) || ((mem_brk + incr) > mem_max_addr)) {
        errno = ENOMEM;
        fprintf(stderr, "ERROR: mem_sbrk failed. Ran out of memory...\n");
        return (void *)-1;
    }
            
    mem_brk += incr;
    return (void *)old_brk;
}

/* 
 * mem_heap_lo - return address of the first heap byte
 */
void *mem_heap_lo(void)
{
    return (void *)mem_start_brk;
}

/* 
 * mem_heap_hi - return address of last heap byte
 */
void *mem_heap_hi(void)
{
    return (void *)(mem_brk - 1);
}

/* 
 * mem_heapsize() - returns the heap size in bytes
 */
size_t mem_heapsize(void) 
{
    return (size_t)(mem_brk - mem_start_brk);
}

/* 
 * mem_pagesize() - returns the system page size in bytes
 */
size_t mem_pagesize(void)
{
    return (size_t)getpagesize();
}

