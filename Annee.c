#include "Annee.h"
#include <stdio.h> 

void creationTableau(DonneesAnnee tab[]){
  
  for(int i = 0; i<TAILLE; i++){
      tab[i].accidents = 0;
      tab[i].indemnes = 0;
      tab[i].tues = 0;
      tab[i].graves = 0;
      tab[i].legers = 0;
  }
}

int chargerDonnees(const char* nomFichier, DonneesAnnee tab[]){
  FILE *f = fopen(nomFichier, "r");
  if(f == NULL){
    printf(ROUGE"Erreur, impossible d'ouvrir le fichier %s.\n" RESET , nomFichier);
      return -1;
  }

  Victime vic;
  int statut;
  long long derniereCle = -1;

  while((statut = recup_ligne(f, &vic)) != 0) {
    if(statut == 1 && vic.annee >= 2005 && vic.annee <= 2024){
      int indice = vic.annee - 2005;

      long long cle = (long long)vic.annee * 100000000LL + vic.idCollision; //compter +1 accident seulement quand on change d'accident
      if(cle != derniereCle){
        tab[indice].accidents++;
        derniereCle = cle;
      }

      if(vic.gravite == 1){
          tab[indice].indemnes ++;
      }
      else if(vic.gravite == 2){
          tab[indice].tues ++;
      }
      else if(vic.gravite == 3){
          tab[indice].graves ++;
      }
      else if(vic.gravite == 4){
          tab[indice].legers ++;
      }
      }
    }
fclose(f);
return 0;
  }

void afficherMenuAnnee(DonneesAnnee tab[]){
  int annee = 0;
  do{
    printf("Saisir une annee a consulter (2005-2024) ou 0 pour quitter :\n");
    if( scanf(" %d", &annee) != 1){
      printf(ROUGE"Erreur : veuillez saisir un nombre.\n" RESET );
      annee = -1;
      while (getchar() != '\n');
    }
    else{
      if(annee>=2005 && annee<=2024){
        int indice = annee - 2005;
        printf(BLEU"┌───────────────────────────────────┐\n");
        printf(BLEU"│ Annee %-27d │\n", annee);
        printf(BLEU"├───────────────────────────────────┤\n");
        printf(BLEU"│ %-10d accidents              │\n", tab[indice].accidents);
        printf(BLEU"│ %-10d indemnes               │\n", tab[indice].indemnes);
        printf(BLEU"│ %-10d tues                   │\n", tab[indice].tues);
        printf(BLEU"│ %-10d blesses graves         │\n", tab[indice].graves);
        printf(BLEU"│ %-10d blesses legers         │\n", tab[indice].legers);
        printf(BLEU"└───────────────────────────────────┘\n"RESET);
      }
      else if(annee!=0){
      printf(ROUGE"Erreur : Saisir une annee entre (2005-2024).\n"RESET);
      }
    }
  }
  while(annee!=0);
}

void executerModeAnnee(const char* nomFichier){
DonneesAnnee tab[TAILLE];
creationTableau(tab);
if( chargerDonnees(nomFichier, tab) != -1){
afficherMenuAnnee(tab);
}
}



