#ifndef ALGO3_H
#define ALGO3_H

#include "../gererMem/memory.h"
#include "../others/others.h"
#include <stdio.h>  


int compterMots3( char** mots , size_t nb_mots , Word **resultat,size_t *mots_distincts, InfoMem *infoMem);

int compareCount(const void *a , const void *b );

int compareMot(const void *a , const void *b); 
 

#endif 