


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "mm.h"
#include "memlib.h"

int main(int argc __attribute__((unused)), char **argv __attribute__((unused)))
{
    printf("Starting test...\n");
    
    // Initialize the memory system
    printf("Calling mem_init...\n");
    mem_init();
    printf("mem_init completed.\n");
    
    // Test basic malloc functionality
    printf("Testing malloc implementation...\n");
    
    // Initialize the allocator
    printf("Calling mm_init...\n");
    if (mm_init() != 0) {
        printf("mm_init failed!\n");
        return 1;
    }
    printf("mm_init passed.\n");
    
    // Test malloc
    void *ptr1 = mm_malloc(100);
    if (ptr1 == NULL) {
        printf("mm_malloc(100) failed!\n");
        return 1;
    }
    printf("mm_malloc(100) passed, ptr = %p\n", ptr1);
    
    // Test free
    mm_free(ptr1);
    printf("mm_free(ptr1) passed.\n");
    
    // Test malloc again
    void *ptr2 = mm_malloc(200);
    if (ptr2 == NULL) {
        printf("mm_malloc(200) failed!\n");
        return 1;
    }
    printf("mm_malloc(200) passed, ptr = %p\n", ptr2);
    
    // Test realloc
    void *ptr3 = mm_realloc(ptr2, 300);
    if (ptr3 == NULL) {
        printf("mm_realloc(ptr2, 300) failed!\n");
        return 1;
    }
    printf("mm_realloc(ptr2, 300) passed, ptr = %p\n", ptr3);
    
    // Test calloc
    void *ptr4 = mm_calloc(10, 20);
    if (ptr4 == NULL) {
        printf("mm_calloc(10, 20) failed!\n");
        return 1;
    }
    printf("mm_calloc(10, 20) passed, ptr = %p\n", ptr4);
    
    // Check heap consistency
    mm_checkheap();
    printf("mm_checkheap passed.\n");
    
    // Clean up
    mm_free(ptr3);
    mm_free(ptr4);
    
    printf("All tests passed!\n");
    return 0;
}


