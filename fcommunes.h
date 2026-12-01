#ifndef FCOMMUNES_H
#define FCOMMUNES_H
#include <stdio.h>
#include <stdlib.h>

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



int lire_ligne(File *file, victime *victime);
int verifint();

#endif

//Affichage commun//


  

