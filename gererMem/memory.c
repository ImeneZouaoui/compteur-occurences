#include "memory.h" 
#include <stdio.h>
#include <stdlib.h>

void *myMalloc(size_t size, InfoMem* infoMem){
    void* ptr = malloc(size); 
    if (ptr!=NULL) {
        infoMem->cumul_alloc+=size ; 
        size_t mem_courante =infoMem->cumul_alloc-infoMem->cumul_desalloc ; 
        if(mem_courante>infoMem->max_alloc)
            infoMem->max_alloc=mem_courante ; 
    }
    return ptr;
}

void *myRealloc(void *ptr, size_t new_size, InfoMem *infoMem, size_t old_size){
    void *new_ptr = realloc(ptr, new_size);
    if (new_ptr != NULL) {
        if (new_ptr == ptr) { // Pas de déplacement : même adresse qu'avant
            if (new_size > old_size) {
                infoMem->cumul_alloc += (new_size - old_size);
            } else if (new_size < old_size) {
                infoMem->cumul_desalloc += (old_size - new_size);
            }
        } else {  // Déplacement : on compte comme un free + malloc
            infoMem->cumul_alloc  += new_size;
            infoMem->cumul_desalloc += old_size;
        }

        size_t mem_courante = infoMem->cumul_alloc - infoMem->cumul_desalloc;
        if (mem_courante > infoMem->max_alloc) {
            infoMem->max_alloc = mem_courante;
        }
    }
    return new_ptr;
}

void myFree(void *ptr, InfoMem *infoMem, size_t old_size){
    if(ptr!=NULL){
        infoMem->cumul_desalloc+=old_size ; 
        free(ptr) ; 
    }
}