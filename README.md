# Projet CrashTech

## Pour compiler :
Aller dans le dossier du projet sur le terminal et taper :
- make

Pour supprimer les .o et l'executable :
- make clean

## Pour executer :
Il faut lancer l'executable avec le mode voulu et le fichier csv :
- ./crashTech YEAR_DATA data.csv
- ./crashTech AGE_DATA data.csv
- ./crashTech CRASH_DATA data.csv

## Utilisation :
- YEAR_DATA : le programme demande une annee entre 2005 et 2024 et affiche le nombre d'accidents, d'indemnes, de tues et de blesses. Taper 0 pour quitter.
- AGE_DATA : on choisit les filtres (conducteur/passager/pieton et le genre) puis ca affiche les stats par age et par tranches d'age.
- CRASH_DATA : un menu s'affiche pour chercher et voir les infos d'un accident.
