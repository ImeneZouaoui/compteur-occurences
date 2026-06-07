#include "gererMem/memory.h"
#include "others/others.h"
#include "algo1/algo1.h"
#include "algo2/algo2.h"
#include "algo3/algo3.h"
#include "algo4/algo4.h"
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

void mode_emploi(){
    printf("\n");
    printf("\n");
    printf("\n");
    printf("SYNOPSIS :\n");
    printf(" ./nomprogramme [-n int] [-a algo1/algo2/algo3] [--help] "
           "[-r fichierdesortie] [-p fichierdeperf] [-g fichiergraphe] [fichier1] [fichier2] ... \n");

    printf("\nDESCRIPTION :\n");
    printf("  Analyse un ou plusieurs fichiers texte et affiche les mots les plus frequents\n");
    printf("  ainsi que leur nombre d'occurrences, en utilisant l'algorithme choisi.\n");

    printf("\nOPTIONS :\n");
    printf("  -n int           Nombre de mots a afficher (tous par defaut).\n");
    printf("  -l int           Taille minimale des mots à afficher .\n");
    printf("  -a algo          Algorithme a utiliser (algo1, algo2, algo3, ...).\n");
    printf("  --help           Affiche ce message d'aide et quitte.\n");
    printf("  -r fichier       Ecrit les mots et leurs occurrences dans 'fichier'.\n");
    printf("  -f fichier       Fichier contenant une liste de mots interdits(1/ligne).\n");
    printf("  -t fichier       Fichier contenant une liste de mots autorises(1/ligne).\n");
    printf("  -p fichier       Ecrit les performances (temps, memoire) dans 'fichier'.\n");
    printf("  -g fichier       Dessine le graphe representant les occurances des mots les plus recurrents .\n");
    printf("\nARGUMENTS :\n");
    printf("  fichier1 ...     Un ou plusieurs fichiers texte a analyser.\n");
}

int main(int argc , char *argv[]){
    //pour la durée d'execution 
    clock_t debut = clock();

    int opt_n=0 ; //nbr mots à afficher 
    size_t nbr_mots_demandes = 0 ; 
    int opt_l=0; //taille min des mots 
    size_t taille_mots_demandee = 0 ; 
    int opt_a=0 ; //algo choisi 
    char *choix_algo; 
    int opt_r=0 ; //fichier de sortie résultats
    char *fichier_sortie ; 
    int opt_p=0 ; //fichier de performances
    char *fichier_perfs ; 
    int opt_h=0 ; //afficher help
    int opt_g=0; //fichier graph pour mots les plus reccurents 
    char *fichier_graph ; 
    int opt_f=0 ; //fichier mots interdits 
    char *fichier_interdits; 
    int opt_t=0; //fichier mots autorises 
    char *fichier_autorises;

    if (argc < 2) {
        mode_emploi();
        return 1;
    }

    int j = 1;
    while (j < argc && argv[j][0] == '-') {
        if (strcmp(argv[j], "--help") == 0) {
            mode_emploi();
            return 0; 
        }
        //récupérer nbr de mots à afficher 
        else if (argv[j][1] == 'n') {
            if (j + 1 >= argc) {
                printf("Option -n requiert un entier.\n");
                return 1;
            }
            opt_n = 1;
            nbr_mots_demandes = atoi(argv[j + 1]);
            j += 2;
        }
        //recupérer taille min des mots à afficher 
        else if (argv[j][1] == 'l') {
            if (j + 1 >= argc) {
                printf("Option -l requiert un entier.\n");
                return 1;
            }
            opt_l = 1;
            taille_mots_demandee = atoi(argv[j + 1]);
            j += 2;
        }
        //récupérer algorithme à utiliser 
        else if (argv[j][1] == 'a') {
            if (j + 1 >= argc) {
                printf("Option -a requiert un nom d'algorithme.\n");
                return 1;
            }
            opt_a = 1;
            choix_algo = argv[j + 1];
            j += 2;
        }
        //récupérer le nom du fichier qui contient le resultat 
        else if (argv[j][1] == 'r') {
            if (j + 1 >= argc) {
                printf("Option -r requiert un nom de fichier.\n");
                return 1;
            }
            opt_r = 1;
            fichier_sortie = argv[j + 1];
            j += 2;
        }

        //récupérer le nom du fichier qui contient les performances 
        else if (argv[j][1] == 'p') {
            if (j + 1 >= argc) {
                printf("Option -p requiert un nom de fichier.\n");
                return 1;
            }
            opt_p = 1;
            fichier_perfs = argv[j + 1];
            j += 2;
        } 
        //récupérer le nom du fichier qui contient graphe 
        else if (argv[j][1] == 'g') {
            if (j + 1 >= argc) {
                printf("Option -g requiert un nom de fichier.\n");
                return 1;
            }
            opt_g = 1;
            fichier_graph = argv[j + 1];
            j += 2;
        }
        //récupérer nom fichier contenant mots interdits 
        else if (argv[j][1] == 'f') {
            if (j + 1 >= argc) {
                printf("Option -f requiert un nom de fichier.\n");
                return 1;
            }
            opt_f = 1;
            fichier_interdits = argv[j + 1];
            j += 2;
        }
        //récupérer nom fichier contenant mots autorises
        else if (argv[j][1] == 't') {
            if (j + 1 >= argc) {
                printf("Option -t requiert un nom de fichier.\n");
                return 1;
            }
            opt_t = 1;
            fichier_autorises = argv[j + 1];
            j += 2;
        }
        else {
            printf("Option inconnue : %s\n", argv[j]);
            j++;  
        }
    }
    //S'assurer qu'un algorithme a bien été chosi 
    if (opt_a!=1){
        printf("Le choix d'un algorithme est obligatoire! \n");
        mode_emploi();
        return 1;
    }
    
    int index_file= j ; //index du 1er fichier à lire ;

    //Execution du programme à l'aide du 1er algo : Tableau non trié
    if(strcmp(choix_algo, "algo1")==0){
        InfoMem infoMem = {0,0,0}; 
        //recupérer liste des interdits/autorises 
        char **interdits = NULL;
        size_t nb_interdits = 0;
        if(opt_f){
            if(!lireMots1(fichier_interdits,&interdits,&nb_interdits,taille_mots_demandee,&infoMem)){
                return 1 ; 
            } 
        }
        char **autorises = NULL;
        size_t nb_autorises = 0;
        if(opt_t){
            if(!lireMots1(fichier_autorises,&autorises,&nb_autorises,taille_mots_demandee,&infoMem)){
                return 1 ; 
            } 
        }
        for (int i = index_file ; i<argc;i++){
            char **mots; 
            size_t nb_mots=0; 
            size_t mots_distincts ; 
            Word *resultat ;
            lireMots2(argv[i],&mots, &nb_mots,taille_mots_demandee,interdits,nb_interdits,autorises,nb_autorises,&infoMem); 
            compterMots1(mots,nb_mots,&resultat,&mots_distincts,&infoMem);
            qsort(resultat,mots_distincts,sizeof(Word),compare); 
            clock_t fin = clock();
            double temps = ((double)(fin - debut)) / CLOCKS_PER_SEC;
            int nb_a_afficher = (int)mots_distincts;
            if (opt_n && mots_distincts>nbr_mots_demandes) 
                nb_a_afficher = nbr_mots_demandes;
            printf("\nVoici les %zu premiers mots tries par occurences : \n",nbr_mots_demandes);
            for (int i = 0; i < nb_a_afficher; i++) {
                printf("%s : %zu\n", resultat[i].mot, resultat[i].count);
            }
            printf("\nPerformances : \n"); 
            printf("Temps d'execution : %.6f secondes\n", temps);

            // Ecrire le resultat dans un fichier txt 
            if (opt_r==1){
                FILE *fichier_resultat = NULL; 
                fichier_resultat= fopen(fichier_sortie,"w"); 
                if(fichier_resultat == NULL){
                    printf("erreur impossible d'ouvrir le fichier de sortie \n"); 
                    return 1; 
                }
                //affichage de chaque mot du fichier avec leur occurence (par ordre decroissant)
                for (int i = 0; i < nb_a_afficher; i++) {
                    fprintf(fichier_resultat, "%s : %zu\n", resultat[i].mot, resultat[i].count);
                }
                printf("\nresultats ecrits dans %s\n",fichier_sortie);
                fclose(fichier_resultat);
            }
            // Ecrire les performances dans un fichier 
            if (opt_p==1){
                FILE *perf_file = fopen(fichier_perfs, "a");
                if (perf_file) {
                    fprintf(perf_file, "%s,%zu,%.6f,%zu,%zu\n",
                            argv[i],          // nom du fichier
                            mots_distincts,   // nombre de mots
                            temps,            // temps
                            infoMem.cumul_alloc,
                            infoMem.max_alloc);
                    fclose(perf_file);
                    printf("Performances ajoutees dans %s\n", fichier_perfs);
                } else {
                    printf("Impossible d'ouvrir le fichier de perfs %s\n", fichier_perfs);
                }
            }
            //Fichier graphe mots les plus recurrents 
            if(opt_g){
                FILE *graph_file = fopen(fichier_graph, "w");
                if (graph_file != NULL) {
                    fprintf(graph_file, "mot,occurrences\n");  
                    
                    int nb_graphique = (mots_distincts < 20) ? mots_distincts : 20;
                    for (int i = 0; i < nb_graphique; i++) {
                        fprintf(graph_file, "%s,%zu\n", resultat[i].mot, resultat[i].count);
                    }
                    fclose(graph_file);
                    printf("Top mots écrits dans %s\n", fichier_graph);
                }
            }
            //on libere 
            for (size_t i = 0; i < nb_mots; i++) {
                myFree(mots[i], &infoMem, strlen(mots[i]) + 1);  // libère chaque char*
            }
            myFree(mots, &infoMem, nb_mots * sizeof(char*)); 
            for (size_t i = 0; i < mots_distincts; i++) {
                myFree(resultat[i].mot, &infoMem, strlen(resultat[i].mot) + 1);
            }
            myFree(resultat, &infoMem, sizeof(Word) * mots_distincts);
            // libérer la liste des mots interdits
            if (interdits != NULL) {
                for (size_t i = 0; i < nb_interdits; i++) {
                    myFree(interdits[i], &infoMem, strlen(interdits[i]) + 1);
                }
                myFree(interdits, &infoMem, nb_interdits * sizeof(char*));
            }

            // libérer la liste des mots autorisés
            if (autorises != NULL) {
                for (size_t i = 0; i < nb_autorises; i++) {
                    myFree(autorises[i], &infoMem, strlen(autorises[i]) + 1);
                }
                myFree(autorises, &infoMem, nb_autorises * sizeof(char*));
            }
            printf("\nMemoire utilisee :\n");
            printf("Total alloue: %zu octets\n", infoMem.cumul_alloc);
            printf("Total desalloue: %zu octets\n", infoMem.cumul_desalloc);
            printf("Memoire finale: %zu octets\n", infoMem.cumul_alloc - infoMem.cumul_desalloc);
            printf("Pic memoire: %zu octets\n", infoMem.max_alloc);
            printf("\n");
            
        }
    }
    //Execution du programme à l'aide du 2eme algo : Algorithme chaine triée 
    if(strcmp(choix_algo, "algo2")==0){
        for (int i = index_file ; i<argc;i++){
            InfoMem infoMem = {0,0,0};
            char **interdits = NULL;
            size_t nb_interdits = 0;
            if(opt_f){
                if(!lireMots1(fichier_interdits,&interdits,&nb_interdits,taille_mots_demandee,&infoMem)){
                    return 1 ; 
                } 
            }
            char **autorises = NULL;
            size_t nb_autorises = 0;
            if(opt_t){
                if(!lireMots1(fichier_autorises,&autorises,&nb_autorises,taille_mots_demandee,&infoMem)){
                    return 1 ; 
                } 
            }
            FILE *fichier = fopen(argv[i],"r"); 
            if (fichier == NULL){
                printf("erreur impossible d'ouvrir le fichier\n"); 
                return 1; 
            }
            printf("Fichier ouvert avec succes\n"); 
            //test avec la fonction extrairemot 
            Mot_occ *liste = NULL;
            char *mot; 
            while((mot = extraireMot4(fichier,taille_mots_demandee,interdits,nb_interdits,autorises,nb_autorises,&infoMem))!=NULL){
                if((mot[0] == '\0')){
                    myFree(mot, &infoMem, 1);
                }else{
                    liste = insererMot4(liste,mot, &infoMem);  
                }
            }
            fclose(fichier); 

            Mot_occ *courant = liste;
            int nb_mots = compterMot(liste);
            Mot_occ **tableau = listeVersTableau(liste, nb_mots, &infoMem);
            qsort(tableau, nb_mots, sizeof(Mot_occ*), comparerOccurrences);
            // on arrete le chronometre
            clock_t fin = clock(); 
            double temps = ((double)(fin-debut))/CLOCKS_PER_SEC; 
            // pour afficher le nombre de mot que veut l'utilisateur 
            int nb_a_afficher=0; 
            if (opt_n) {
                nb_a_afficher = nbr_mots_demandes;
            } else {
                nb_a_afficher = nb_mots;  
            }

            if (nb_a_afficher > nb_mots) {
                nb_a_afficher = nb_mots;
            }
            printf("\nVoici les %zu premiers mots tries par occurences : \n",nbr_mots_demandes);
            for (int i = 0; i < nb_a_afficher; i++) {
                printf("%s : %d\n", tableau[i]->mot, tableau[i]->nb_occ);
            }
            //PARTIE performances
            printf("\nPerformances : \n"); 
            printf("Temps d'execution : %.6f secondes\n", temps); 
            // pour copier coller et l'afficher dans un autre fichier txt (1)
            if (opt_r){
                FILE *fichier_resultat = NULL; 
                fichier_resultat= fopen(fichier_sortie,"w"); 
                if(fichier_resultat == NULL){
                    printf("erreur impossible d'ouvrir le fichier de sortie \n"); 
                    return 1; 
                }
                //affichage de chaque mot du fichier avec leur occurence (par ordre decroissant)
                for (int i = 0; i < nb_a_afficher; i++) {
                    printf("%s : %d\n", tableau[i]->mot, tableau[i]->nb_occ);
                    if (fichier_resultat !=NULL)
                        fprintf(fichier_resultat, "%s %d\n", tableau[i]->mot, tableau[i]->nb_occ);
                }
                if (fichier_resultat !=NULL)
                    printf("\nresultats ecrits dans %s\n",fichier_sortie);
                fclose(fichier_resultat);
            }

            // pour creer le fichier et copier coller les performances
            if (opt_p){
                // on cree un fichier de performances 
                FILE *perf_file = fopen(fichier_perfs, "a") ; 
                // on met a pour ecrire à la fin 
                if(perf_file != NULL){
                    fprintf(perf_file, "%s,%d,%.6f,%zu,%zu\n", 
                        argv[i],           // nom du fichier
                        nb_mots,           // nombre de mots
                        temps,             // temps
                        infoMem.cumul_alloc,  // mémoire
                        infoMem.max_alloc);   // pic
                        printf("performances copies colles !");     
                }
                fclose(perf_file);  
            }  
            //pour graphe occurences 
            if (opt_g) {
                FILE *mots_file = fopen(fichier_graph, "w");
                if (mots_file != NULL) {
                    fprintf(mots_file, "mot,occurrences\n");  
                    
                    int nb_graphique = (nb_a_afficher < 20) ? nb_a_afficher : 20;
                    for (int i = 0; i < nb_graphique; i++) {
                        fprintf(mots_file, "%s,%d\n", tableau[i]->mot, tableau[i]->nb_occ);
                    }
                    fclose(mots_file);
                    printf("Top mots écrits dans %s\n", fichier_graph);
                }
            }
            //on libere le tableau
            myFree(tableau, &infoMem, sizeof(Mot_occ*) * nb_mots);

            // on libere la liste 
            Mot_occ *temp;
            while (liste != NULL) {
                temp = liste;
                liste = liste->suivant;
                //myFree(temp->mot, &infoMem, strlen(temp->mot) + 1);  // Libérer le mot
                myFree(temp->mot, &infoMem, strlen(temp->mot) + 1); // à revoir car dans total dessaloue = nb negatif 
                myFree(temp, &infoMem, sizeof(Mot_occ));  // Libérer le maillon
            }
            // libérer la liste des mots interdits
            if (interdits != NULL) {
                for (size_t i = 0; i < nb_interdits; i++) {
                    myFree(interdits[i], &infoMem, strlen(interdits[i]) + 1);
                }
                myFree(interdits, &infoMem, nb_interdits * sizeof(char*));
            }

            // libérer la liste des mots autorisés
            if (autorises != NULL) {
                for (size_t i = 0; i < nb_autorises; i++) {
                    myFree(autorises[i], &infoMem, strlen(autorises[i]) + 1);
                }
                myFree(autorises, &infoMem, nb_autorises * sizeof(char*));
            }
            printf("\nMemoire utilisee :\n");
            printf("Total alloue: %zu octets\n", infoMem.cumul_alloc);
            printf("Total desalloue: %zu octets\n", infoMem.cumul_desalloc);
            printf("Memoire finale: %zu octets\n", infoMem.cumul_alloc - infoMem.cumul_desalloc);
            printf("Pic memoire: %zu octets\n", infoMem.max_alloc);
            printf("\n");
        }
    }
    //Execution du programme à l'aide du 3eme algo : Tableau trié avec dichotomie
    if(strcmp(choix_algo, "algo3")==0){
        for (int i = index_file ; i<argc;i++){
            char **mots; 
            InfoMem infoMem = {0,0,0}; 
            //recupérer liste des interdits/autorises 
            char **interdits = NULL;
            size_t nb_interdits = 0;
            if(opt_f){
                if(!lireMots1(fichier_interdits,&interdits,&nb_interdits,taille_mots_demandee,&infoMem)){
                    return 1 ; 
                } 
            }
            char **autorises = NULL;
            size_t nb_autorises = 0;
            if(opt_t){
                if(!lireMots1(fichier_autorises,&autorises,&nb_autorises,taille_mots_demandee,&infoMem)){
                    return 1 ; 
                } 
            }
            size_t nb_mots=0; 
            size_t mots_distincts ; 
            Word *resultat ; 
            lireMots2(argv[i],&mots, &nb_mots,taille_mots_demandee,interdits,nb_interdits,autorises,nb_autorises,&infoMem); 
            qsort(mots, nb_mots, sizeof(char*), compareMot);
            compterMots3(mots,nb_mots,&resultat,&mots_distincts,&infoMem);
            qsort(resultat,mots_distincts,sizeof(Word),compare); 
            clock_t fin = clock();
            double temps = ((double)(fin - debut)) / CLOCKS_PER_SEC;
            int nb_a_afficher = mots_distincts;

            if (opt_n && mots_distincts>nbr_mots_demandes)
                nb_a_afficher = nbr_mots_demandes;
            
            printf("\nVoici les %zu premiers mots tries par occurences : \n",nbr_mots_demandes);
            for (int i = 0; i < nb_a_afficher; i++) {
                printf("%s : %zu\n", resultat[i].mot, resultat[i].count);
            }
            printf("\nPerformances : \n"); 
            printf("Temps d'execution : %.6f secondes\n", temps);

            // Ecrire le resultat dans un fichier txt 
            if (opt_r==1){
                FILE *fichier_resultat = NULL; 
                fichier_resultat= fopen(fichier_sortie,"w"); 
                if(fichier_resultat == NULL){
                    printf("erreur impossible d'ouvrir le fichier de sortie \n"); 
                    return 1; 
                }
                //affichage de chaque mot du fichier avec leur occurence (par ordre decroissant)
                for (int i = 0; i < nb_a_afficher; i++) {
                    fprintf(fichier_resultat, "%s : %zu\n", resultat[i].mot, resultat[i].count);
                }
                printf("\nresultats ecrits dans %s\n",fichier_sortie);
                fclose(fichier_resultat);
            }
            // Ecrire les performances dans un fichier 
            if (opt_p==1){
                FILE *perf_file = fopen(fichier_perfs, "a");
                if (perf_file) {
                    fprintf(perf_file, "%s,%zu,%.6f,%zu,%zu\n",
                            argv[i],          // nom du fichier
                            mots_distincts,   // nombre de mots
                            temps,            // temps
                            infoMem.cumul_alloc,
                            infoMem.max_alloc);
                    fclose(perf_file);
                    printf("Performances ajoutees dans %s\n", fichier_perfs);
                } else {
                    printf("Impossible d'ouvrir le fichier de perfs %s\n", fichier_perfs);
                }
            }
            //Fichier graphe mots les plus recurrents 
            if(opt_g){
                FILE *graph_file = fopen(fichier_graph, "w");
                if (graph_file != NULL) {
                    fprintf(graph_file, "mot,occurrences\n");  
                    
                    int nb_graphique = (mots_distincts < 20) ? mots_distincts : 20;
                    for (int i = 0; i < nb_graphique; i++) {
                        fprintf(graph_file, "%s,%zu\n", resultat[i].mot, resultat[i].count);
                    }
                    fclose(graph_file);
                    printf("Top mots écrits dans %s\n", fichier_graph);
                }
            }
            //on libere 
            for (size_t i = 0; i < nb_mots; i++) {
                myFree(mots[i], &infoMem, strlen(mots[i]) + 1);  // libère chaque char*
            }
            myFree(mots, &infoMem, nb_mots * sizeof(char*)); 
            for (size_t i = 0; i < mots_distincts; i++) {
                myFree(resultat[i].mot, &infoMem, strlen(resultat[i].mot) + 1);
            }
            myFree(resultat, &infoMem, sizeof(Word) * mots_distincts);
            // libérer la liste des mots interdits
            if (interdits != NULL) {
                for (size_t i = 0; i < nb_interdits; i++) {
                    myFree(interdits[i], &infoMem, strlen(interdits[i]) + 1);
                }
                myFree(interdits, &infoMem, nb_interdits * sizeof(char*));
            }

            // libérer la liste des mots autorisés
            if (autorises != NULL) {
                for (size_t i = 0; i < nb_autorises; i++) {
                    myFree(autorises[i], &infoMem, strlen(autorises[i]) + 1);
                }
                myFree(autorises, &infoMem, nb_autorises * sizeof(char*));
            }
            printf("\nMemoire utilisee :\n");
            printf("Total alloue: %zu octets\n", infoMem.cumul_alloc);
            printf("Total desalloue: %zu octets\n", infoMem.cumul_desalloc);
            printf("Memoire finale: %zu octets\n", infoMem.cumul_alloc - infoMem.cumul_desalloc);
            printf("Pic memoire: %zu octets\n", infoMem.max_alloc);
            printf("\n");  
        }  
    }

    if(strcmp(choix_algo, "algo4")==0){
        for (int i = index_file ; i<argc;i++){
            InfoMem infoMem = {0,0,0}; 
            //recupérer liste des interdits/autorises 
            char **interdits = NULL;
            size_t nb_interdits = 0;
            if(opt_f){
                if(!lireMots1(fichier_interdits,&interdits,&nb_interdits,taille_mots_demandee,&infoMem)){
                    return 1 ; 
                } 
            }
            char **autorises = NULL;
            size_t nb_autorises = 0;
            if(opt_t){
                if(!lireMots1(fichier_autorises,&autorises,&nb_autorises,taille_mots_demandee,&infoMem)){
                    return 1 ; 
                } 
            }
            FILE *fichier = fopen(argv[i],"r"); 
            if (fichier == NULL){
                printf("erreur impossible d'ouvrir le fichier\n"); 
                return 1; 
            }
            printf("Fichier ouvert avec succes\n"); 
            //test avec la fonction extrairemot 
            Mot_occ *liste = NULL;
            char *mot; 
            while((mot = extraireMot4(fichier,taille_mots_demandee,interdits,nb_interdits,autorises,nb_autorises,&infoMem))!=NULL){
                if((mot[0] == '\0')){
                    myFree(mot, &infoMem, 1);
                }else{
                    liste = insererMot4(liste,mot, &infoMem);  
                }
            }
            fclose(fichier); 

            Mot_occ *courant = liste;
            int nb_mots = compterMot4(liste);
            Mot_occ **tableau = listeVersTableau4(liste, nb_mots, &infoMem);
            qsort(tableau, nb_mots, sizeof(Mot_occ*), comparerOccurrences);
            // on arrete le chronometre
            clock_t fin = clock(); 
            double temps = ((double)(fin-debut))/CLOCKS_PER_SEC; 
            // pour afficher le nombre de mot que veut l'utilisateur 
            int nb_a_afficher=0; 
            if (opt_n) {
                nb_a_afficher = nbr_mots_demandes;
            } else {
                nb_a_afficher = nb_mots;  
            }

            if (nb_a_afficher > nb_mots) {
                nb_a_afficher = nb_mots;
            }
            printf("\nVoici les %zu premiers mots tries par occurences : \n",nbr_mots_demandes);
            for (int i = 0; i < nb_a_afficher; i++) {
                printf("%s : %d\n", tableau[i]->mot, tableau[i]->nb_occ);
            }
            //PARTIE performances
            printf("\nPerformances : \n"); 
            printf("Temps d'execution : %.6f secondes\n", temps); 
            // pour copier coller et l'afficher dans un autre fichier txt (1)
            if (opt_r){
                FILE *fichier_resultat = NULL; 
                fichier_resultat= fopen(fichier_sortie,"w"); 
                if(fichier_resultat == NULL){
                    printf("erreur impossible d'ouvrir le fichier de sortie \n"); 
                    return 1; 
                }
                //affichage de chaque mot du fichier avec leur occurence (par ordre decroissant)
                for (int i = 0; i < nb_a_afficher; i++) {
                    printf("%s : %d\n", tableau[i]->mot, tableau[i]->nb_occ);
                    if (fichier_resultat !=NULL)
                        fprintf(fichier_resultat, "%s %d\n", tableau[i]->mot, tableau[i]->nb_occ);
                }
                if (fichier_resultat !=NULL)
                    printf("\nresultats ecrits dans %s\n",fichier_sortie);
                fclose(fichier_resultat);
            }

            // pour creer le fichier et copier coller les performances
            if (opt_p){
                // on cree un fichier de performances 
                FILE *perf_file = fopen(fichier_perfs, "a") ; 
                // on met a pour ecrire à la fin 
                if(perf_file != NULL){
                    fprintf(perf_file, "%s,%d,%.6f,%zu,%zu\n", 
                        argv[i],           // nom du fichier
                        nb_mots,           // nombre de mots
                        temps,             // temps
                        infoMem.cumul_alloc,  // mémoire
                        infoMem.max_alloc);   // pic
                        printf("performances copies colles !");     
                }
                fclose(perf_file);  
            }
            //pour graphe occurences 
            if (opt_g) {
                FILE *mots_file = fopen(fichier_graph, "w");
                if (mots_file != NULL) {
                    fprintf(mots_file, "mot,occurrences\n");  
                    
                    int nb_graphique = (nb_a_afficher < 20) ? nb_a_afficher : 20;
                    for (int i = 0; i < nb_graphique; i++) {
                        fprintf(mots_file, "%s,%d\n", tableau[i]->mot, tableau[i]->nb_occ);
                    }
                    fclose(mots_file);
                    printf("Top mots écrits dans %s\n", fichier_graph);
                }
            }
            //on libere le tableau
            myFree(tableau, &infoMem, sizeof(Mot_occ*) * nb_mots);

            // on libere la liste 
            Mot_occ *temp;
            while (liste != NULL) {
                temp = liste;
                liste = liste->suivant;
                //myFree(temp->mot, &infoMem, strlen(temp->mot) + 1);  // Libérer le mot
                myFree(temp->mot, &infoMem, strlen(temp->mot) + 1);   
                myFree(temp, &infoMem, sizeof(Mot_occ));  // Libérer le maillon
            }
            // libérer la liste des mots interdits
            if (interdits != NULL) {
                for (size_t i = 0; i < nb_interdits; i++) {
                    myFree(interdits[i], &infoMem, strlen(interdits[i]) + 1);
                }
                myFree(interdits, &infoMem, nb_interdits * sizeof(char*));
            }

            // libérer la liste des mots autorisés
            if (autorises != NULL) {
                for (size_t i = 0; i < nb_autorises; i++) {
                    myFree(autorises[i], &infoMem, strlen(autorises[i]) + 1);
                }
                myFree(autorises, &infoMem, nb_autorises * sizeof(char*));
            }
            printf("\nMemoire utilisee :\n");
            printf("Total alloue: %zu octets\n", infoMem.cumul_alloc);
            printf("Total desalloue: %zu octets\n", infoMem.cumul_desalloc);
            printf("Memoire finale: %zu octets\n", infoMem.cumul_alloc - infoMem.cumul_desalloc);
            printf("Pic memoire: %zu octets\n", infoMem.max_alloc);
            printf("\n");
        }
    }
    
    return 0 ; 
}
