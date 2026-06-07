#ifndef OTHERS_H
#define OTHERS_H

#include "../gererMem/memory.h"
#include <stdio.h>  

typedef struct { 
    char *mot ; 
    size_t count ;                                                                                                                                                
}Word ; 

int dans_liste(char *mot, char **liste, size_t n);
int lireMots1(const char *filename , char*** mots , size_t *nb_mots ,size_t taille_mots, InfoMem *infoMem);
int lireMots2(const char *filename , char*** mots , size_t *nb_mots ,
    size_t taille_mots, char **interdits,  size_t nb_interdits,
    char **autorises,size_t nb_autorises,InfoMem *infoMem);

#endif 