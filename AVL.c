#include "AVL.h"

pVic creerVictime(Victime vic) {        //crée une victime
    pVic nouv = malloc(sizeof(Vic));
    if(nouv == NULL){
        exit(1);
    }
    nouv->age = vic.age;
    nouv->gravite = vic.gravite;
    nouv->genre = vic.genre;
    nouv->suivant = NULL;
    return nouv;
}

pVehicule creerVehicule(Victime vic) {        //crée un vehicule et rentre premiere victime
    pVehicule nouv = malloc(sizeof(Vehicule));
    if(nouv == NULL){
        exit(1);
    }
    nouv->ID = vic.idVehicule;
    nouv->trajet = vic.typeTrajet;
    nouv->victimes = creerVictime(vic);
    nouv->suivant = NULL;
    return nouv;
}

pArbre creerArbre(Victime vic){         //crée un noeud et rentre premier vehicule
    pArbre n = malloc(sizeof(Arbre));
    if(n == NULL){
        exit(1);
    }
    n->yearId = (long long)(vic.annee * 100000000LL) + vic.idCollision;
    n->vehicules = creerVehicule(vic);
    n->equilibre = 0;
    n->fg = NULL;
    n->fd = NULL;
    return n;
}

pArbre RotationGauche(pArbre a){
    if(a == NULL || a->fd == NULL){
        return a;
    }
    pArbre temp = a->fd;
    a->fd = temp->fg;
    temp->fg = a;
    maj_equilibre(a);
    maj_equilibre(temp);
    return temp;
}

pArbre RotationDroite(pArbre a){
    if(a == NULL || a->fg == NULL){
        return a;
    }
    pArbre temp = a->fg;
    a->fg = temp->fd;
    temp->fd = a;
    maj_equilibre(a);
    maj_equilibre(temp);
    return temp;
}

void insererVictime(pVehicule v, Victime vic) {        //ajoute une victime a un vehicule
    pVic nouv = creerVictime(vic);
    nouv->suivant = v->victimes;
    v->victimes = nouv;
}

void insererVehicule(pArbre a, Victime vic) {        //ajoute une un vehicule a un noeud
    pVehicule nouv = creerVehicule(vic);
    nouv->suivant = a->vehicules;
    a->vehicules = nouv;
}

pArbre insererAVL(pArbre a, Victime vic){
    if(a == NULL){
        return creerArbre(vic);
    }
    pArbre temp = a;
    if(temp->yearId == (long long)(vic.annee * 100000000LL) + vic.idCollision){
        pVehicule vtmp = temp->vehicules;
        while(vtmp != NULL){
            if(vtmp->ID == vic.idVehicule){
                insererVictime(vtmp, vic);
                return a;
            }
            vtmp = vtmp->suivant;
        }
        insererVehicule(a, vic);
        return a;
    }
    if(temp->yearId > (long long)(vic.annee * 100000000LL) + vic.idCollision){
            temp->fg = insererAVL(temp->fg, vic);
    }
    if(temp->yearId < (long long)(vic.annee * 100000000LL) + vic.idCollision){
        temp->fd = insererAVL(temp->fd, vic);
    }
    return reequilibrer(temp);
}

pArbre DoubleRotationDroite(pArbre a){
    if(a == NULL || a->fg == NULL){
        return a;
    }
    a->fg = RotationGauche(a->fg);
    a = RotationDroite(a);
    return a;
}

pArbre DoubleRotationGauche(pArbre a){
    if(a == NULL || a->fd == NULL){
        return a;
    }
    a->fd = RotationDroite(a->fd);
    a = RotationGauche(a);
    return a;
}

int hauteur(pArbre a) {
    if (a == NULL) return 0;
    return a->hauteur;
}

int calcul_equilibre(pArbre a){
    if(a == NULL){
        return 0;
    }
    return hauteur(a->fd) - hauteur(a->fg);
}

void maj_equilibre(pArbre a) {
    if (a == NULL) return;

    int hg = hauteur(a->fg);
    int hd = hauteur(a->fd);
    if(hg < hd){
        a->hauteur = 1 + hd;
    }
    else{
        a->hauteur = 1 + hg;
    }
    a->equilibre = hd - hg;
}

pArbre reequilibrer(pArbre a){
    if(a == NULL){
        return a;
    }
    maj_equilibre(a);
    if(a->equilibre == -2){
        if(calcul_equilibre(a->fg) > 0){
            return DoubleRotationDroite(a);
        }
        else{
            return RotationDroite(a);
        }
    }
    if(a->equilibre == 2){
        if(calcul_equilibre(a->fd) < 0){
            return DoubleRotationGauche(a);
        }
        else{
            return RotationGauche(a);
        }
    }
    return a;
}

pArbre faireAVL(FILE *fichier){
    pArbre a = NULL;
    Victime vic;
    int ligne;
    while ((ligne = recup_ligne(fichier, &vic)) != 0) {
        if(ligne == 1){
        a = insererAVL(a, vic);
        }
        else{
        }
    }
    return a;
}

void parcoursPrefixe(pArbre a){
    if(a != NULL){
        printf("%lld ", a->yearId);
        parcoursPrefixe(a->fg);
        parcoursPrefixe(a->fd);
    }
}

pArbre rechercheAVL(pArbre a, int annee, int id){
	if(a == NULL){
		printf("L'accident recherché n'existe pas");
		return NULL;
	}
    long long cle = (long long)annee*100000000LL + id;
    if(a->yearId == cle){
         return a;
    }
    if (cle < a->yearId){
        return rechercheAVL(a->fg, annee, id);
    }
    return rechercheAVL(a->fd, annee, id);
    
}

void afficherAccident(pArbre a){
        if(a == NULL){
		exit(10);
	}
	int annee = (int)(a->yearId / 100000000LL);
        int id = (int)(a->yearId % 100000000LL);
        char t[30];
	printf(BLEU "┌──────────────────────────────────────────────┐\n");
	if(id > 99){
                printf("│%d      Id %d                              │\n", annee, id);
        }
	if(id > 9){
                printf("│%d      Id %d                               │\n", annee, id);
        }
        else{
                printf("│%d      Id %d                                │\n", annee, id);
        }
        printf("│                                              │\n");
        printf("├──────────────────────────────────────────────┤\n");
        printf("├──────────────────────────────────────────────┤\n");
	pArbre temp = a;
	pVehicule vtmp = temp->vehicules;
	int n = 1;
	int c = 1;
	while(vtmp != NULL){
	    if(vtmp->trajet <=0){
	        strcpy(t, "Non Renseigné");
	        printf("│                  %s                │\n", t);
	    }
	    if(vtmp->trajet == 1){
	        strcpy(t, "Domicile - travail");
	        printf("│                %s            │\n", t);
	    }
	    if(vtmp->trajet == 2){
	        strcpy(t, "Domicile - ecole");
	        printf("│                %s          │\n", t);
	    }
	    if(vtmp->trajet == 3){
	        strcpy(t, "Courses");
	        printf("│                    %s                   │\n", t);
	    }
	    if(vtmp->trajet == 4){
	        strcpy(t, "Déplacement professionnel");
	        printf("│                %s          │\n", t);
	    }
	    if(vtmp->trajet == 5){
	        strcpy(t, "loisirs");
	        printf("│                    %s                   │\n", t);
	    }
	    if(vtmp->trajet >= 6){
	        strcpy(t, "Déplacement autre");
	        printf("│                %s            │\n", t);
	    }
	    printf("│Vehicule %d: ", n);
	    pVic victemp = vtmp->victimes;
	    int saut = 0;
	    while(victemp != NULL){
	        if(saut == 0){
		    printf("-Victime %d    ", c);
		}
		if(saut == 1){
		    printf("│            -Victime %d    ", c);
		}
		if(victemp->age < 10){
	                printf("%d ans               │\n│             ", victemp->age);
	        }
	        if(victemp->age > 9){
	                printf("%d ans              │\n│             ", victemp->age);
	        }
	        if(victemp->genre == 1){
	            printf("             masculin            │\n│             ");
	        }
	        else if(victemp->genre == 2){
	            printf("             feminin             │\n│             ");
	        }
	        else{
	            printf("             genre non renseigné\n│          ");
	        }
	        if(victemp->gravite == 1){
	            printf(VERT"             indemne             "BLEU);
	            printf("│\n│                                              │\n");
	        }
	        else if(victemp->gravite == 2){
	            printf(ROUGE"             tué                 "BLEU);
	            printf("│\n│                                              │\n");
	        }
	        else if(victemp->gravite == 3){
	            printf(ORANGE"             blessé grave        "BLEU);
	            printf("│\n│                                              │\n");
	        }
	        else{
	            printf(JAUNE"             blessé léger        "BLEU);
	            printf("│\n│                                              │\n");
	        }
	        c = c+1;
	        victemp = victemp->suivant;
	        saut = 1;
	    }
	    n = n+1;
	    vtmp = vtmp->suivant;
	    if(vtmp != NULL){
	            printf("├──────────────────────────────────────────────┤\n");
	    }
	      
	}
	printf("│                                              │\n");
	printf("└──────────────────────────────────────────────┘\n"RESET);
}

void menu(FILE* f){
    printf("\n------------------------------------------------------------------\n");
    printf("------------------------------------------------------------------\n");
    printf(GRAS "Bienvenue sur le mode CRASH_DATA\n\n"RESET);
    
    
    printf("Construction de l'AVL...\n");
    pArbre arbre = faireAVL(f);
    fclose(f);
    if (arbre == NULL) {
        printf(ROUGE"L'AVL est vide.\n"RESET);
        exit(11);
    }
    printf(VERT"Construction terminée.\n\n"RESET);
    int u = 1;
    while(u == 1){
        int x, y;
        
        printf("Donnez l'année de l'accident a rechercher : ");
        x = verifint();
        while(x < 2005 || x > 2024){
                printf(ROUGE"\nCette année n'est pas dans les données\nChoisissez entre 2005 et 2024\n"RESET);
                x = verifint();
        }
        printf("\nDonnez l'id de l'accident a rechercher : ");
        y = verifint();
        
        pArbre cible = rechercheAVL(arbre, x, y);
	    
        afficherAccident(cible);
        
        printf("Voulez vous rechercher un autre accident ?\nTapez 1 pour oui ou 0 pour non\n");
        u = verifint();
        while(u != 1 && u!=0){
                printf(ROUGE"\nErreur : Tapez '1' pour continuer ou '0' pour quitter\n"RESET);
                x = verifint();
        }
    }
}


/*
─ / │ / ┌ / ┐ / └ / ┘ / ├ / ┤ / ┬ / ┴ / ┼
*/
