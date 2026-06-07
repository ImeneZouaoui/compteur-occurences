#ifndef ALGO4_H
#define ALGO4_H

#include "../gererMem/memory.h"
#include <stdio.h>  
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../algo2/algo2.h" 
#include "../others/others.h" 


char* extraireMot4(FILE *fichier,size_t taille_mots, char **interdits,  size_t nb_interdits,
    char **autorises,size_t nb_autorises, InfoMem * infoMem); 

Mot_occ* insererMot4(Mot_occ *tete, char *mot, InfoMem *infoMem); 

int compterMot4(Mot_occ *liste); 

Mot_occ** listeVersTableau4(Mot_occ *liste, int taille, InfoMem *infoMem);

int comparerOccurrences4(const void *a, const void *b);

#endif 