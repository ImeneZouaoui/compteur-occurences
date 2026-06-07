#include "../gererMem/memory.h"
#include "others.h"
#include "../algo1/algo1.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>


int dans_liste(char *mot, char **liste, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(mot, liste[i]) == 0)
            return 1;
    }
    return 0;
}

int lireMots1(const char *filename , char*** mots , size_t *nb_mots ,size_t taille_mots, InfoMem *infoMem){
    FILE *f =fopen(filename,"r"); 
    if (f==NULL) { 
        printf("Erreur ouverture du fichier .\n"); 
        return 0 ;   
    }

    size_t max_mots = 100 ; 
    size_t compt_mots= 0 ; 
    char **tab= myMalloc(max_mots * sizeof(char*), infoMem) ; 
    if (tab==NULL){
        fclose(f);
        printf("Erreur allocation . \n"); 
        return 0 ;  
    }

    int c  ; 
    char mot[50]; 
    int len=0; 

    while ((c = fgetc(f)) != EOF){
        if (!isalpha(c) && c != '-') 
            continue;
        if (compt_mots==max_mots){
            size_t nv_max= max_mots+50; 
            char **nv_tab=myRealloc(tab,nv_max * sizeof(char*),infoMem,max_mots * sizeof(char*));
            if(nv_tab==NULL){
                fclose(f); 
                printf("Erreur allocation.\n"); 
                return 0 ;     
            }
            tab=nv_tab; 
            max_mots= nv_max; 
        }
        len=0; 
        while(c!=' ' && c!='\t' && c!='\n' && c != EOF){
            if(len<49){
                mot[len]=c ; 
                len++; 
            }
            c=fgetc(f);   
        }
        mot[len]='\0'; 
        if(taille_mots!=0){
            if (len>=taille_mots){
                tab[compt_mots] = myMalloc((len + 1) * sizeof(char), infoMem);
                if (tab[compt_mots] == NULL){
                    fclose(f);
                    printf("Erreur allocation.\n");
                    return 0;
                }
                strcpy(tab[compt_mots], mot);
                compt_mots++; 
            }
        }else{
            tab[compt_mots] = myMalloc((len + 1) * sizeof(char), infoMem);
            if (tab[compt_mots] == NULL){
                fclose(f);
                printf("Erreur allocation.\n");
                return 0;
            }
            strcpy(tab[compt_mots], mot);
            compt_mots++; 
        }  
    }
    fclose(f);
    if (compt_mots < max_mots) { 
        char **nv_tab = myRealloc(tab, compt_mots * sizeof(char*), infoMem, max_mots * sizeof(char*));
        if (nv_tab != NULL) {
            tab = nv_tab;
            max_mots = compt_mots;
        }
    }
    *mots=tab; 
    *nb_mots = compt_mots; 
    return 1 ;
}

int lireMots2(const char *filename , char*** mots , size_t *nb_mots ,size_t taille_mots, char **interdits,  size_t nb_interdits,char **autorises,size_t nb_autorises,InfoMem *infoMem){ 
    FILE *f =fopen(filename,"r"); 
    if (f==NULL) { 
        printf("Erreur ouverture du fichier .\n"); 
        return 0 ;   
    }

    size_t max_mots = 100 ; 
    size_t compt_mots= 0 ; 
    char **tab= myMalloc(max_mots * sizeof(char*), infoMem) ; 
    if (tab==NULL){
        fclose(f);
        printf("Erreur allocation . \n"); 
        return 0 ;  
    }

    int c ; 
    char mot[50]; 
    int len=0; 
    int valide; 
    while ((c = fgetc(f)) != EOF){
        if (!isalpha(c) && c != '-') 
            continue;
        if (compt_mots==max_mots){
            size_t nv_max= max_mots+50; 
            char **nv_tab=myRealloc(tab,nv_max * sizeof(char*),infoMem,max_mots * sizeof(char*));
            if(nv_tab==NULL){
                fclose(f); 
                printf("Erreur allocation.\n"); 
                return 0 ;     
            }
            tab=nv_tab; 
            max_mots= nv_max; 
        }
        len=0; 
        while(c!=' ' && c!='\t' && c!='\n' && c != EOF){
            if(len<49){
                mot[len]=c ; 
                len++; 
            }
            c=fgetc(f);   
        }
        mot[len]='\0';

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

        if (valide){
            if(taille_mots!=0){
                if (len>=taille_mots){
                    tab[compt_mots] = myMalloc((len + 1) * sizeof(char), infoMem);
                    if (tab[compt_mots] == NULL){
                        fclose(f);
                        printf("Erreur allocation.\n");
                        return 0;
                    }
                    strcpy(tab[compt_mots], mot);
                    compt_mots++; 
                }
            }else{
                tab[compt_mots] = myMalloc((len + 1) * sizeof(char), infoMem);
                if (tab[compt_mots] == NULL){
                    fclose(f);
                    printf("Erreur allocation.\n");
                    return 0; 
                }
                strcpy(tab[compt_mots], mot);
                compt_mots++; 
            }
        }     
    }
    fclose(f);
    if (compt_mots < max_mots) {
        size_t perte = max_mots - compt_mots; 
        char **nv_tab = myRealloc(tab, compt_mots * sizeof(char*), infoMem, max_mots * sizeof(char*));
        if (nv_tab != NULL) {
            tab = nv_tab;
            max_mots = compt_mots;
        }
    }
    *mots=tab; 
    *nb_mots = compt_mots; 
    return 1 ;
}
