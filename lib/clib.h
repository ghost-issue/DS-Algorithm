#ifndef clib_H
#define clib_H

#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <errno.h>

// 從Heap申請新記憶體空間
inline void* safe_malloc(size_t size){
    void *ptr = malloc(size);
    if(!ptr){
        fprintf(stderr, "malloc() failed for size %zu byte(s)\n", size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

// variable with init value
inline void* safe_calloc(size_t size, size_t type_size){
    void *ptr = calloc(size, type_size);
    if(!ptr){ // ptr中是否存放分配好的記憶體空間(heap)
        fprintf(stderr, "calloc() failed for size %zu byte(s)\n", size * type_size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

// It takes a pointer to some previously-allocted memory (by malloc()) and a new size for the memory region to be.
//
// And **reassign ptr**
inline void* safe_realloc(void *ptr, size_t size){
    void *tmp_ptr = realloc(ptr, size);
    if(!tmp_ptr){
        perror("realloc failed, keeping same size\n");
        return ptr;
    }
    return tmp_ptr;
}

// remove dangling pointer
// **ptr as same as *&ptr(C++)
inline void safe_free(void **ptr){
    if(ptr && *ptr){
        free(*ptr);
        *ptr = NULL;
    }
}

#endif
