#ifndef FCOMMUNES_H
#define FCOMMUNES_H
#include <stdio.h>
#include <stdlib.h>

//couleurs
#define RESET   "\033[0m"
#define ROUGE     "\033[31m"
#define VERT   "\033[32m"
#define JAUNE   "\033[93m"
#define BLEU    "\033[34m"
#define MAGENTA   "\033[35m"
#define CYAN  "\033[36m"
#define BLANC    "\033[37m"
#define ORANGE "\033[38;5;202m"
#define GRAS        "\033[1m"

typedef struct{
  int annee;  
  int idCollision;
  int idVehicule;
  int localisation;
  int typeUtilisateur;
  int gravite;
  int genre;
  int naissance;
  int typeTrajet;
  int age;
}Victime;



int recup_ligne(FILE *file, Victime *victime);
int verifint();

#endif
