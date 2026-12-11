#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fcommunes.h"

typedef struct {
  int femme;
  int homme;
  int autre;
}Genre;


typedef struct ChainonAge{
  int age;
  Genre conducteur;
  Genre passager;
  Genre pieton;
  struct ChainonAge * suivant;
}ChainonAge;



ChainonAge *creerVictimeAge(int age);
ChainonAge *creerChainonAge(int age);
int categorieAge(int age);
void compterVictime(ChainonAge *statAge, int typeUtilisateur, int genre);
void ajouterAgeVictime(ChainonAge ** debut, Victime victime);
unsigned int compterVictimesFiltres(ChainonAge *age, int filtreType, int filtreGenre);
void afficherPyramideAge(ChainonAge *debut, int filtreType, int filtreGenre);
void afficherTrancheAge(ChainonAge *debut, int filtreType, int filtreGenre);
void menuFiltresAge(int *filtreType, int *filtreGenre);
void executeAge(FILE* f);
