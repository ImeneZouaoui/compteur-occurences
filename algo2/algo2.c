#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "../gererMem/memory.h"  
#include "algo2.h"  
#include "../others/others.h"



char* extraireMot(FILE *fichier,size_t taille_mots, char **interdits,  size_t nb_interdits,char **autorises,size_t nb_autorises, InfoMem * infoMem){
    char mot[100]; //un mot de max 100 lettres 
    int caractere; 

    //pour le problème des espaces avant le mot ou ponctuation 
    while((caractere= fgetc(fichier))!=EOF){
        if(isalpha(caractere)|| caractere=='-'){
            break; 
        }
    }
    //si ya pas de caractere dans le fichier ça renvoie NULL
    if (caractere == EOF){
        return NULL; 
    }
    int i = 0; 
    mot[i]=tolower(caractere); 
    i++; // pour pas perdre le premier caractere

    // on passe au caractère suivant à chaque tour 
    while ((caractere= fgetc(fichier)) !=EOF){
        if(isalpha(caractere) || caractere =='-'){
            mot[i] = tolower(caractere);
            i++;  // on ajoute dans le tableau mot et on construit le mot petit à petit en miniscule
        } else{
            break; 
        }    
    }
    mot[i]='\0';
    
    int len = i;
    int valide ; 
    if(interdits!=NULL) {
        valide=1;
        if (dans_liste(mot,interdits,nb_interdits))
            valide =0 ; 
    }else if (autorises!=NULL){
        valide=0;
        if (dans_liste(mot,autorises, nb_autorises))
            valide =1 ;
    }else {
        valide = 1 ; 
    }
    if (!valide || (taille_mots != 0 && len < (int)taille_mots)){
        if (!valide || (taille_mots != 0 && len < (int)taille_mots)) {
            char *mot_vide = myMalloc(1, infoMem);
            if (!mot_vide) return NULL; // erreur réelle
            mot_vide[0] = '\0';
            return mot_vide;
        }
    }

    char *mot_entier = myMalloc((i+1)*sizeof(char), infoMem); 
    // on alloue en fonction de ce qui est rempli et pas 100 
    //pour pas gaspiller de la mémoire
    strcpy(mot_entier,mot);
    return mot_entier; 
}

Mot_occ* insererMot(Mot_occ *tete, char *mot, InfoMem *infoMem){

    //cas 1
    if (tete == NULL){
        Mot_occ *nouveau = myMalloc(sizeof(Mot_occ), infoMem); 
        nouveau->mot = mot; 
        nouveau->nb_occ = 1; 
        nouveau->suivant = NULL; 
        return nouveau;  
    }

    //cas 2
    Mot_occ *courant = tete; 
    while(courant !=NULL){
        //on utilise strcmp pour comparer les mots
        //pour le coup si c'est les meme 
        if (strcmp(courant->mot, mot)==0){
            courant->nb_occ++; 
            myFree(mot, infoMem, strlen(mot) + 1);
            return tete; 
        }
        courant = courant->suivant; 
    }

    //cas 3a -> doit etre insere au debut 
    if (strcmp(mot, tete->mot) < 0) {
        Mot_occ *nouveau = myMalloc(sizeof(Mot_occ), infoMem); 
        nouveau->mot = mot; 
        nouveau->nb_occ = 1; 
        nouveau->suivant = tete; 
        return nouveau; // et hop c'est mis dans l'odre
    }

    //cas 3b -> doit etre insere au milieu ou fin 
    Mot_occ *precedent = NULL;
    Mot_occ *crt = tete;  
    while(crt !=NULL){
        if (strcmp(mot,crt->mot)<0){
            break; 
        }
        precedent = crt; 
        crt = crt->suivant; 

        Mot_occ *nouveau = myMalloc(sizeof(Mot_occ), infoMem); 
        nouveau->mot = mot;
        nouveau->nb_occ = 1;
        nouveau->suivant = crt;  

        if (precedent != NULL){
            precedent->suivant = nouveau; 
        } else {
            tete = nouveau; 
        }
        return tete;
    }
    return tete; 
}

int compterMot(Mot_occ *liste){
    int cmpt = 0; 
    Mot_occ *ptr = liste; 
    while(ptr != NULL){
        cmpt++; 
        ptr = ptr->suivant; 
    }
    return cmpt; 
}

Mot_occ** listeVersTableau(Mot_occ *liste, int taille, InfoMem *infoMem) {
    Mot_occ **tab = myMalloc(sizeof(Mot_occ*) * taille, infoMem);  
    int position = 0; 
    
    Mot_occ *ptr = liste; 
    while(ptr !=NULL){
        tab[position] = ptr; 
        position++; 
        ptr = ptr->suivant; 
    }
    return tab; 
}

int comparerOccurrences(const void *a, const void *b) {
    Mot_occ *mot1 = *(Mot_occ**)a;
    Mot_occ *mot2 = *(Mot_occ**)b;
    return mot2->nb_occ - mot1->nb_occ;
}

// pour moi 
// Mot_occ *un_mot => pointe vers un mot 
// Mot_occ **tableau => pointe vers une tableau de pointeurs 
// donc 2 fois 