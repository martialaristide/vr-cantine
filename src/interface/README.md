# src/interface

Ce que la personne servie lit et entend : le panneau de consignes et le son placé (jalon 3). Les calculs sont dans deux fichiers sans dépendance au kit, testés à part ; le dessin et l'appel au moteur audio sont dans `src/piece/main.cpp`.

## Les fichiers

- `panneau.h` : le texte (quatre lignes, cent caractères au plus, majuscules sans accent), la police de 5 x 7 cases, la taille des lettres, la lisibilité (pixels couverts, verdict ILLISIBLE / PENIBLE / LISIBLE), d'où le panneau se lit (DOS, TROP_PRES, VU) et les pavés à dessiner.
- `son.h` : la position de l'auditeur (tête plus décalage de monde), le gain attendu du modèle inverse, l'occlusion à trois rayons contre les meubles.
- `test_interface.cpp` : 59 vérifications.
- `../piece/panneau.txt` : le texte du panneau, qu'on modifie sans recompiler. Quatre lignes, quarante caractères par ligne, cent caractères en tout.

## Tester sans kit

```bash
cd src/interface
clang++ -std=c++17 -Wall -Wextra -I ../interaction test_interface.cpp -o test_interface && ./test_interface
```

## Comment la taille des lettres est décidée

La lettre doit couvrir au moins 20 pixels de la place de lecture la plus lointaine. Le programme lit la vraie densité de l'œil (pixels de l'image divisés par le champ horizontal, en degrés), prend la plus grande distance entre le panneau et un point où la personne peut se téléporter, et calcule `h = 2 d tan(A / 2)` avec `A = 20 / densité`. Il compare à la règle du cours `h = d / 57` et garde la plus grande des deux hauteurs. Les valeurs obtenues sont écrites dans le journal au lancement et dans `MESURES.md`.

## Le son

Une source synthétique (un ronflement grave et un tic toutes les deux secondes, produits par le programme) est posée au four. À chaque image, le moteur audio reçoit la position de l'auditeur (la tête plus le décalage de la téléportation), l'avant et le haut de la tête, et l'occlusion : un tiers par rayon bloqué sur trois. La distance minimale d'un mètre évite un gain énorme tout près de l'oreille. Le son n'est pas un enregistrement de la cantine ; c'est dit dans `CREDITS.md`.
