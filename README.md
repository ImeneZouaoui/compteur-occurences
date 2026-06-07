# compteur-occurences
Algorithmes d'analyse de fréquence d'apparition de mots dans un texte 


===========================================
PROJET - Compteur d'occurrences des mots
L2-Info - Semestre 3 - 2025/2026
===========================================

DESCRIPTION :
-------------
Ce programme analyse un ou plusieurs fichiers texte et compte les occurrences 
de chaque mot. Les mots sont définis comme des suites de lettres (majuscules 
ou minuscules) éventuellement séparées par des tirets.

Le programme affiche les mots triés par nombre d'occurrences décroissant et 
permet de comparer différents algorithmes en termes de performances (temps 
d'exécution et mémoire utilisée).

ALGORITHMES IMPLÉMENTÉS :
--------------------------
1. algo1 - Tableau non trié (algo1.c)
   - Stockage des mots dans un tableau dynamique
   - Recherche linéaire pour chaque mot
   - Tri final par occurrences avec qsort
   - Complexité : O(n²) pour le comptage, O(m log m) pour le tri

2. algo2 - Liste chaînée triée alphabétiquement (algo2.c)
   - Insertion triée alphabétiquement pendant la construction
   - Recherche optimisée grâce au tri
   - Tri final par occurrences avec qsort
   - Complexité : O(n·m) pour le comptage, O(m log m) pour le tri

3. algo3 - Tableau trié  (algo3.c)
   - Tri alphabétique du tableau de mots en entrée
   - Recherche dichotomique pour compter les occurrences
   - Tri final par occurrences avec qsort
   - Complexité : O(n log n) pour le tri initial, O(m log m) pour le tri final

4. algo4 - Liste chaînée non triée (algo4.c)
   - Insertion en fin de liste (pas de tri)
   - Recherche linéaire complète pour chaque mot
   - Tri final par occurrences avec qsort
   - Complexité : O(n·m) pour le comptage, O(m log m) pour le tri
   
   Avec n = nombre total de mots, m = nombre de mots distincts

COMPILATION :
-------------
Pour compiler le programme complet avec tous les algorithmes :
    gcc -IgererMem -Iothers -Ialgo1 -Ialgo2 -Ialgo3 -Ialgo4 main.c 	gererMem/memory.c others/others.c algo1/algo1.c algo2/algo2.c 	algo3/algo3.c algo4/algo4.c -o projet

UTILISATION :
-------------
Syntaxe :
    ./programme [-n int] [-l int] [-a algo] [--help] [-r fichier] 
                [-f fichier] [-t fichier] [-p fichier] [-g fichier] 
                fichier1 fichier2 ...

Options obligatoires :
    -a algo          Algorithme à utiliser (algo1, algo2, algo3, algo4)

Options facultatives :
    -n int           Nombre de mots à afficher (par défaut : tous)
    -l int           Taille minimale des mots à considérer
    -r fichier       Fichier où écrire les résultats
    -f fichier       Fichier contenant les mots interdits (un par ligne)
    -t fichier       Fichier contenant les mots autorisés (un par ligne)
    -p fichier       Fichier où écrire les performances (CSV)
    -g fichier       Fichier CSV pour graphique des mots fréquents
    --help           Affiche l'aide

Arguments :
    fichier1 ...     Un ou plusieurs fichiers texte à analyser

Exemples :
    # Analyser un fichier avec algo2, afficher les 20 premiers mots
    ./programme -a algo2 -n 20 testes/livre.txt

    # Comparer les performances de algo1 et algo3
    ./programme -a algo1 -n 10 -p perf.csv testes/livre.txt
    ./programme -a algo3 -n 10 -p perf.csv testes/livre.txt

    # Filtrer les mots et générer un graphique
    ./programme -a algo2 -l 5 -f testes/stop_words.txt -g testes/mots_top.csv 	livre.txt

    # Analyser plusieurs fichiers
    ./programme -a algo4 -r resultats.txt testes/fichier1.txt 	testes/fichier2.txt

SCRIPTS PYTHON :
----------------
Pour générer les graphiques de performances :
    python3 visualisation.py

Pour générer le graphique en barres des mots les plus fréquents :
    python3 graphique_amelioration.py

Prérequis : matplotlib et pandas
    pip install matplotlib pandas


ARBORESCENCE DU PROJET :
------------------------
.
├── main.c                      # Programme principal
├── memory.h / memory.c         # Gestion mémoire (myMalloc, myFree, myRealloc)
├── others.h / others.c         # Fonctions auxiliaires (lecture, tri)
├── algo1.h / algo1.c           # Implémentation algorithme 1
├── algo2.h / algo2.c           # Implémentation algorithme 2
├── algo3.h / algo3.c           # Implémentation algorithme 3
├── algo4.h / algo4.c           # Implémentation algorithme 4
├── scripts            
    ├──  visualisation.py       	# Script pour graphiques de performances
    └── graphique_amelioration.py   # Script pour graphique des mots fréquents
├── README.txt                  # Ce fichier sert de mode d’emploi
└── testes/                     # Fichiers de test
    ├── livre.txt
    └── mots_autorises.txt







AMÉLIORATIONS IMPLÉMENTÉES :
-----------------------------
Filtrage des mots interdits (option -f)
  - Permet d'exclure les mots vides (stop words) de l'analyse


Filtrage des mots autorisés (option -t)
  - Permet de n'analyser qu'un sous-ensemble de mots

Filtrage par taille minimale (option -l)
  - Ignore les mots trop courts (utile pour éliminer articles, prépositions)

Génération d'un graphique en barres des mots les plus fréquents
  - Le programme génère un fichier CSV (option -g)
  - Le script Python crée un graphique avec matplotlib

Support de fichiers multiples
  - Possibilité d'analyser plusieurs fichiers en une seule exécution

Algorithme supplémentaire (algo4.c) 

PERFORMANCES MESURÉES :
-----------------------
Le programme mesure et affiche :
- Temps d'exécution total (en secondes)
- Mémoire totale allouée (en octets)
- Mémoire totale désallouée (en octets)
- Mémoire finale (doit être 0 si pas de fuite)
- Pic mémoire (maximum atteint pendant l'exécution)

Ces données peuvent être exportées en CSV (option -p) pour analyse ultérieure.

RÉSULTATS ATTENDUS :
--------------------
Ordre de performance (du plus rapide au plus lent) sur fichiers volumineux :
1. algo3 (tableau trié) - Excellent pour gros volumes
2. algo2 (liste triée) - Bon compromis
3. algo1 (tableau non trié) - Simple mais lent
4. algo4 (liste non triée) - Le plus lent

Pour la mémoire :
- algo1 : Consommation élevée due aux réallocations fréquentes
- algo2 et algo4 : Mémoire des listes chaînées (pointeurs supplémentaires)
- algo3 : Stocke tous les mots en mémoire avant tri

NOTES TECHNIQUES :
------------------
- Les performances sont mesurées avec les fonctions myMalloc/myFree/myRealloc
  selon les spécifications du sujet
- Les mots sont normalisés en minuscules pour le comptage
- Le tri final se fait par occurrences décroissantes avec qsort
- Les tirets ('-') sont considérés comme faisant partie des mots
- Les caractères non alphabétiques servent de séparateurs

LIMITATIONS CONNUES :
---------------------
- Les mots de plus de 100 caractères sont tronqués
- Les encodages non-ASCII peuvent causer des problèmes