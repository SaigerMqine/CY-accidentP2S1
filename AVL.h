#ifndef AVL_H
#define AVL_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fcommunes.h"

typedef struct Vic{
    int age;
    int genre;
    int gravite;
    struct Vic* suivant;
}Vic;

typedef Vic* pVic;

typedef struct Vehicule{
    int ID;
    int trajet;
    pVic victimes;
    struct Vehicule* suivant;
}Vehicule;

typedef Vehicule* pVehicule;

typedef struct Arbre{
    long long yearId;
    int equilibre;
    int hauteur;
    pVehicule vehicules;
    struct Arbre *fg;
    struct Arbre *fd;
}Arbre;

typedef Arbre *pArbre;


pVic creerVictime(Victime vic);
pVehicule creerVehicule(Victime vic);
pArbre creerArbre(Victime vic);
pArbre RotationGauche(pArbre a);
pArbre RotationDroite(pArbre a);
void insererVictime(pVehicule v, Victime vic);
void insererVehicule(pArbre a, Victime vic);
pArbre insererAVL(pArbre a, Victime vic);
pArbre DoubleRotationDroite(pArbre a);
pArbre DoubleRotationGauche(pArbre a);
int hauteur(pArbre a);
int calcul_equilibre(pArbre a);
void maj_equilibre(pArbre a);
pArbre reequilibrer(pArbre a);
pArbre faireAVL(FILE *fichier);
void afficherAccident(pArbre a);
pArbre rechercheAVL(pArbre a, int annee, int id);
void menu(FILE* f);

#endif
