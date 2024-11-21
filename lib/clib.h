#ifndef clib_H
#define clib_H
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>


void* safe_malloc(size_t size);
void* safe_calloc(size_t size, size_t type_size);
void* safe_realloc(void *ptr, size_t size);

#endif
