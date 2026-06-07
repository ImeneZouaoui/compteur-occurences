#ifndef ALGO2_H
#define ALGO2_H

#include "memory.h"
#include "../others/others.h"
#include <stdio.h>  
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// liste chainée pour garder en memoire chaque mot 
typedef struct maillon {
    char *mot;
    int nb_occ;
    struct maillon *suivant;
} Mot_occ;  

char* extraireMot(FILE *fichier,size_t taille_mots, char **interdits,  size_t nb_interdits,
    char **autorises,size_t nb_autorises, InfoMem * infoMem); 

Mot_occ* insererMot(Mot_occ *tete, char *mot, InfoMem *infoMem); 

int compterMot(Mot_occ *liste); 

Mot_occ** listeVersTableau(Mot_occ *liste, int taille, InfoMem *infoMem);

int comparerOccurrences(const void *a, const void *b);

#endif 