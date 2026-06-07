#include "../gererMem/memory.h"
#include "../others/others.h"
#include "algo1.h"
#include <stdio.h>
#include <string.h>

int compterMots1( char **mots , size_t nb_mots , Word **resultat, size_t *mots_distincts, InfoMem *infoMem){
    size_t max_mots = 100 ; 
    size_t compt_mots = 0 ; 
    Word *tab=myMalloc(max_mots*sizeof(Word),infoMem) ;
    if(!tab){
        printf("Erreur allocation .\n "); 
        return 0 ; 
    }
    
    for(int i=0 ; i<nb_mots;i++){
        int j = 0 ; 
        int trouve = 0 ; 
        while (j<compt_mots && trouve ==0 ){
            if (strcmp(mots[i],tab[j].mot)==0){
                    tab[j].count++; 
                    trouve=1 ; 
            }
            j++ ; 
        }
        if(!trouve){
            if (compt_mots==max_mots) {
                size_t nv_max= max_mots+50; 
                Word *nv_tab=myRealloc(tab,nv_max*sizeof(Word),infoMem,max_mots*sizeof(Word)); 
                if (!nv_tab){
                    printf("Erreur allocation .\n");
                    return 0 ; 
                }
                tab=nv_tab ; 
                max_mots=nv_max ;  
            }
            size_t len = strlen(mots[i]);
            tab[compt_mots].mot=myMalloc((len+1)*sizeof(char),infoMem); 
            strcpy(tab[compt_mots].mot,mots[i]); 
            tab[compt_mots].count=1 ; 
            compt_mots++;
        }
    }
    if (compt_mots < max_mots) {
        Word *nv_tab = myRealloc(tab, compt_mots * sizeof(Word), infoMem, max_mots * sizeof(Word));
        if (nv_tab != NULL) {
            tab = nv_tab;
            max_mots = compt_mots;
        }
    }
    *resultat=tab ; 
    *mots_distincts=compt_mots; 
    return 1 ;     
}

int compare(const void *a , const void *b ){
    const Word *x= a;
    const Word *y= b;
    if (y->count > x->count) return 1;
    if (y->count < x->count) return -1;
    return 0;
}
