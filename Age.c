#include "Age.h"

ChainonAge *creerChainonAge(int age) {
  ChainonAge *nouveau = malloc(sizeof(ChainonAge));
  if (nouveau == NULL) {
      printf("Erreur : allocation mémoire impossible (création chainon age)\n");
      exit(1);
  }

  nouveau->age = age;
  nouveau->suivant = NULL;

  nouveau->conducteur.homme = 0;    //->quand pointeur vers la structure et . quand directement dans la structre
  nouveau->conducteur.femme = 0;
  nouveau->conducteur.autre = 0;

  nouveau->passager.homme = 0;
  nouveau->passager.femme = 0;
  nouveau->passager.autre = 0;

  nouveau->pieton.homme = 0;
  nouveau->pieton.femme = 0;
  nouveau->pieton.autre = 0;
  
  return nouveau;
}


int categorieAge(int age){    //Bonus par tranche d'age
  //Si age pas valide?
  if(age<13){
    return 1;     //Catégorie 1 = Enfance (0-12ans)
  }else if(age<18){
    return 2;      //Catégorie 2 = Adolescence(13-17ans)
  }else if(age<26){
    return 3;     //Catégorie 3 = Jeune adulte (18-25ans)
  }else if(age<41){
    return 4;     //Catégorie 4 = Adulte 1 (26-40)
  }else if(age<61){
    return 5;    //Catégorie 5 = Adulte 2 (41-60)
  }else if(age<81){
    return 6;     //Catégorie 6 = Sénior 1 (61-80)
  }else {
    return 7;    //Catégorie 7 = Senior 2 (81 et plus)
  }
}

void compterVictime(ChainonAge *statAge, int typeUtilisateur, int genre){    //mets la victme dans la bonne cas (ex : femme piétonne)
  if( typeUtilisateur == 1){
    if(genre == 1){
      ++statAge->conducteur.homme;
    }else if(genre == 2){
      ++statAge->conducteur.femme;
    }else{
      ++statAge->conducteur.autre;
    }
  }else if( typeUtilisateur == 2){
    if(genre == 1){
      ++statAge->passager.homme;
    }else if(genre == 2){
      ++statAge->passager.femme;
    }else{
      ++statAge->passager.autre;
    }
  }else if (typeUtilisateur == 3){
    if(genre == 1){
      ++statAge->pieton.homme;
    }else if(genre == 2){
      ++statAge->pieton.femme;
    }else{
      ++statAge->pieton.autre;
    }
  }else return;
}





void ajouterAgeVictime(ChainonAge ** debut, Victime victime){    //Double pointeur car la tête de liste peut changer (ex : l'age de la victime est inférieur à celui des victimes précedentes)
     //Verifier si age est un entier?//
  ChainonAge * courant = NULL;
  ChainonAge * nouveau = NULL;
  if(victime.age < 0 || victime.age > 130){  //Copie donc pas victime->age
    printf("L'âge n'est pas valide\n");    
    return;
  }else if(*debut == NULL|| victime.age < (*debut)->age) {
    nouveau = creerChainonAge(victime.age);
    nouveau->suivant = *debut;    
    *debut = nouveau;               
    compterVictime(nouveau, victime.typeUtilisateur, victime.genre);
    return;
  }else{
    courant = *debut;
    while (courant->suivant != NULL && courant->suivant->age <= victime.age) {
        courant = courant->suivant;
    }
    if (courant->age == victime.age) {
        compterVictime(courant, victime.typeUtilisateur, victime.genre);
    }else{
      nouveau = creerChainonAge(victime.age);
      nouveau->suivant = courant->suivant; 
      courant->suivant = nouveau;            
      compterVictime(nouveau, victime.typeUtilisateur, victime.genre);
    }
  }
}


unsigned int compterVictimesFiltres(ChainonAge *age, int filtreType, int filtreGenre) {
  unsigned int total = 0;
  if (filtreType == 0) {    //Tous les types
    total += age->conducteur.homme;
    total += age->conducteur.femme;
    total += age->conducteur.autre;

    total += age->passager.homme;
    total += age->passager.femme;
    total += age->passager.autre;

    total += age->pieton.homme;
    total += age->pieton.femme;
    total += age->pieton.autre;
  }
  else if (filtreType == 1) {        //Que les conducteurs
    total += age->conducteur.homme;
    total += age->conducteur.femme;
    total += age->conducteur.autre;
  }else if (filtreType == 2) {        //Que les passagers
    total += age->passager.homme;
    total += age->passager.femme;
    total += age->passager.autre;
  }else if (filtreType == 3) {
        total += age->pieton.homme;     //Que les pietons
        total += age->pieton.femme;
        total += age->pieton.autre;
  }else if (filtreGenre == 1) {        //Que les hommes
    total = 0;
    if (filtreType == 0 || filtreType == 1){
      total += age->conducteur.homme;
    } else if (filtreType == 0 || filtreType == 2){
            total += age->passager.homme;
    }else if (filtreType == 0 || filtreType == 3){
            total += age->pieton.homme;
    }
  }else if (filtreGenre == 2) {           //que les femmes
    total = 0;
    if (filtreType == 0 || filtreType == 1){
      total += age->conducteur.femme;
    }else if (filtreType == 0 || filtreType == 2){
            total += age->passager.femme;
    }else if (filtreType == 0 || filtreType == 3){
            total += age->pieton.femme;
    }
  }else if (filtreGenre == 3) {
    total = 0;
    if (filtreType == 0 || filtreType == 1){
      total += age->conducteur.autre;
    }else if (filtreType == 0 || filtreType == 2){
            total += age->passager.autre;
    }else if (filtreType == 0 || filtreType == 3){
            total += age->pieton.autre;
    }
  }
  return total;
}

      

void afficherPyramideAge(ChainonAge *debut, int filtreType, int filtreGenre) {
  if (debut == NULL) {
      printf("Aucune statistique disponible.\n");
      return;
  }
  unsigned int total = 0;
  ChainonAge *courant = debut;
  while (courant != NULL) {
    total += compterVictimesFiltres(courant, filtreType, filtreGenre);
    courant = courant->suivant;
  }
  if (total == 0) {
      printf("Aucune victime ne correspond aux filtres.\n");
      return;
  } 
  printf(BLEU "┌──────────────────────────────────────────────┐\n");
  printf("        Pyramides des âges        ");
  printf("├──────────────────────────────────────────────┤\n");
  printf("├──────────────────────────────────────────────┤\n");
  printf("Nombre total de victimes : %u\n\n", total);
  courant = debut;
  while (courant != NULL) {
    unsigned int nombre = compterVictimesFiltres(courant, filtreType, filtreGenre);
    if (nombre > 0) {
      float pourcentage = nombre * 100.0 / total;
      /*Utilisation ia pour pourcentage :
         %.2f affiche le pourcentage avec 2 chiffres après la virgule
         %% permet d'afficher le symbole %
         %u affiche le nombre de victimes
      */
      printf("%d ans : %.2f%% (%u victimes)\n",courant->age, pourcentage, nombre);
    }
    courant = courant->suivant;
  } printf("└──────────────────────────────────────────────┘\n"RESET);
}




void afficherTrancheAge(ChainonAge *debut, int filtreType, int filtreGenre) {
  unsigned int statistiques[7] = {0};
  unsigned int total = 0;
  ChainonAge *courant = debut;
  while (courant != NULL) {
    int categorie = categorieAge(courant->age);
    unsigned int nombre = compterVictimesFiltres(courant, filtreType, filtreGenre);
    statistiques[categorie - 1] = statistiques[categorie - 1] + nombre;
    total = total + nombre;
    courant = courant->suivant;
  }if (total == 0) {
    printf(ROUGE"Aucune statistique disponible.\n"RESET);
    return;
  }char *noms[7] = {
        "Enfance (0-12 ans)",
        "Adolescence (13-17 ans)",
        "Jeune adulte (18-25 ans)",
        "Adulte (26-40 ans)",
        "Adulte (41-60 ans)",
        "Senior (61-80 ans)",
        "Senior (81 ans et +)"
    };
    printf(BLEU "┌──────────────────────────────────────────────┐\n");
    printf("        Statistiques par tranches d'âges           ");
    printf("├──────────────────────────────────────────────┤\n");
    for (int i = 0; i < 7; i++) {
      float pourcentage = statistiques[i] * 100.0 / total;
      //pareil ia pour pourcentage
      printf("%s : %u victimes, %.2f%%\n", noms[i], statistiques[i], pourcentage);
    }
    printf("└──────────────────────────────────────────────┘\n"RESET);
}


void menuFiltresAge(int *filtreType, int *filtreGenre) {
  do {
    printf("\n--- TYPE D'UTILISATEUR ---\n");
    printf("0. Tous\n");
    printf("1. Conducteur\n");
    printf("2. Passager\n");
    printf("3. Pieton\n");
    printf("Votre choix : ");
    if (scanf("%d", filtreType) != 1) {
      printf("Saisie invalide.\n");
      int c;
      while ((c = getchar()) != '\n' && c != EOF);
      *filtreType = -1;
      continue;
    }

  } while (*filtreType < 0 || *filtreType > 3);
  do {
    printf("\n--- GENRE ---\n");
    printf("0. Tous\n");
    printf("1. Homme\n");
    printf("2. Femme\n");
    printf("3. Autre\n");
    printf("Votre choix : ");
    if (scanf("%d", filtreGenre) != 1) {
      printf("Saisie invalide.\n");
      int c;
      while ((c = getchar()) != '\n' && c != EOF);
      *filtreGenre = -1;
      continue;
    }
  } while (*filtreGenre < 0 || *filtreGenre > 3);
}


void libererListeAge(ChainonAge *debut) {
  ChainonAge *courant = debut;
  while (courant != NULL) {
    ChainonAge *suivant = courant->suivant;
    free(courant);
    courant = suivant;
  }
}
    
void executeAge(FILE* f){
  if (f==NULL){
    printf(ROUGE"Erreur : fichier non valide\n"RESET);
    exit(1);
  }
  ChainonAge *debut = NULL;
  Victime victime;
  int retour = recup_ligne(f, &victime);     
  while (retour!= 0) {
    if (retour == 1) {
      ajouterAgeVictime(&debut, victime);
    } 
  } fclose(f);
  int filtreType = 0;
  int filtreGenre = 0;
  int choix = 0;
  do {
    printf(BLEU "┌──────────────────────────────────────────────┐\n");
    printf("                      Menu age_data                   \n");
    printf("├──────────────────────────────────────────────┤\n");
    printf("│1. Filtrer                                            │\n");
    printf("│2. Afficher la pyramide des ages                      │\n");
    printf("│3. Afficher par tranches d'age                        │\n");
    printf("│0. Quitter                                            │\n");
    printf("└──────────────────────────────────────────────┘\n"RESET);
    printf("Votre choix : ");
    choix = verifint();

    if (choix == 1) {
      menuFiltresAge(&filtreType, &filtreGenre);
    } else if (choix == 2) {
      afficherPyramideAge(debut, filtreType, filtreGenre);
    } else if (choix == 3) {
      afficherTrancheAge(debut, filtreType, filtreGenre);
    } else if (choix != 0) {
      printf("Choix invalide.\n");
    }
  } while (choix != 0);
  libererListeAge(debut);

  
    exit(2);
}








