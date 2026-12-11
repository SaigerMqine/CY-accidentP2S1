# CY-accidentP2S1
Projet info CY-tech 2026-2027

# Projet CrashTech

Programme en C qui permet d'afficher des statistiques sur les accidents de la route à partir d'un fichier CSV.

## Compilation

Ouvrir un terminal dans le dossier du projet et lancer :

```bash
make
```

Pour supprimer les fichiers `.o` et l'exécutable :

```bash
make clean
```

## Exécution

Pour lancer le programme, il faut préciser le mode voulu et le fichier CSV à utiliser :

```bash
./crashTech <MODE> <fichier.csv>
```

Les 3 modes disponibles :
- `./crashTech YEAR_DATA data.csv` : statistiques par année
- `./crashTech AGE_DATA data.csv` : statistiques par âge
- `./crashTech CRASH_DATA data.csv` : recherche par accident

## Utilisation

- **YEAR_DATA** : le programme demande d'entrer une année entre 2005 et 2024 pour afficher le nombre d'accidents, d'indemnes, de tués et de blessés (graves et légers). Il suffit de taper `0` pour quitter.
- **AGE_DATA** : le programme demande de choisir des filtres (type d'utilisateur et genre), puis affiche la répartition par âge ainsi que par tranches d'âge.
- **CRASH_DATA** : le programme charge les données dans un arbre AVL et affiche un menu pour consulter les informations d'un accident.
