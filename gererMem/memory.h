#ifndef MEMORY_H
#define MEMORY_H

#include <stdio.h> 

typedef struct {
    size_t cumul_alloc ; 
    size_t cumul_desalloc ; 
    size_t max_alloc;
}InfoMem ; 

void* myMalloc(size_t size, InfoMem* infoMem);

void* myRealloc(void* ptr, size_t new_size, InfoMem* infoMem, size_t old_size);

void myFree(void* ptr, InfoMem* infoMem, size_t old_size);

#endif