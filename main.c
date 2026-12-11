#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "AVL.h"
#include "Age.h"
#include "Annee.h"

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf(ROUGE"\nErreur : Nombre d'arguments non valide : %s CRASH_DATA/AGE_DATA/YEAR_DATA fichier.csv\n"RESET, argv[0]);
        return 1;
    }

    if(strcmp(argv[1], "YEAR_DATA") == 0){
        FILE *f = fopen(argv[2], "r");
        if (f==NULL) {
            printf(ROUGE"Erreur ouverture fichier\n"RESET);
            exit(1);
        }
        executerModeAnnee(argv[2]);
    }
    else if(strcmp(argv[1], "AGE_DATA") == 0){
        FILE *f = fopen(argv[2], "r");
        if (f==NULL) {
            printf(ROUGE"Erreur ouverture fichier\n"RESET);
            exit(1);
        }
        executeAge(f);
    }
    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        FILE *f = fopen(argv[2], "r");
        if (f==NULL) {
            printf(ROUGE"Erreur ouverture fichier\n"RESET);
            exit(1);
        }
        menu(f);
    }
    else{
        printf(ROUGE"Mode inconnu.    Utilisez YEAR_DATA; AGE_DATA ou CRASH_DATA\n"RESET);
    }
    return 0;
}
