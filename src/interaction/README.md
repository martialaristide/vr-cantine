# src/interaction

## Le réaménagement (jalon 2)

`reamenagement.h` est le calcul du réaménagement, sans dépendance au kit : viser un meuble avec un rayon, trouver le point du sol visé, saisir, déplacer, tourner et poser un meuble sans qu'il traverse un mur ou un autre, choisir une cible de téléportation et conduire le fondu au noir. `main.cpp` (dans `src/piece/`) ne fait que lire les entrées, dessiner et appeler ces fonctions. Le fichier n'utilise que des tableaux de taille fixe et `cstdio`, `cstring`, `cmath`.

`test_reamenagement.cpp` vérifie ce calcul. Il lit `../piece/objets.txt`, donc il se lance depuis ce dossier :

```bash
clang++ -std=c++17 -Wall -Wextra test_reamenagement.cpp -o test_reamenagement && ./test_reamenagement
```

Il doit afficher `51 verifications, 0 echec(s)`.

## Les croisements (jalon 3)

`croisements.h` dit si un segment du circuit des aliments propres et un segment du circuit de la vaisselle sale ont un point commun, et de quel type, selon la décision 2 de `DECISIONS.md` : franc, contact, superposition ou poste commun. Les coordonnées sont des entiers en centimètres, vus du dessus. Le calcul n'utilise que des produits vectoriels sur ces entiers (en `long long`) : il est exact, sans tolérance.

`test_croisements.cpp` vérifie 22 cas, chacun dans ses 8 variantes (ordre des deux segments, sens de parcours de chacun) :

```bash
clang++ -std=c++17 -Wall -Wextra test_croisements.cpp -o test_croisements && ./test_croisements
```

Il doit afficher `176 verifications, 0 echec(s)`. Les coordonnées des tests sont des cas d'essai, pas des cotes de la cantine.

## À venir

Les deux circuits comme suites de postes, la recherche de tous leurs croisements, puis leur tracé dans la pièce. Les positions des postes devront venir de vraies cotes mesurées.
