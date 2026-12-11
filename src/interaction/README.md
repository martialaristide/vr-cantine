# src/interaction

## Le réaménagement (jalon 2)

`reamenagement.h` est le calcul du réaménagement, sans dépendance au kit : viser un meuble avec un rayon, trouver le point du sol visé, saisir, déplacer, tourner et poser un meuble sans qu'il traverse un mur ou un autre, choisir une cible de téléportation et conduire le fondu au noir. `main.cpp` (dans `src/piece/`) ne fait que lire les entrées, dessiner et appeler ces fonctions. Le fichier n'utilise que des tableaux de taille fixe et `cstdio`, `cstring`, `cmath`.

`test_reamenagement.cpp` vérifie ce calcul. Il lit `../piece/objets.txt`, donc il se lance depuis ce dossier :

```bash
clang++ -std=c++17 -Wall -Wextra test_reamenagement.cpp -o test_reamenagement && ./test_reamenagement
```

Il doit afficher `51 verifications, 0 echec(s)`.

## À venir

Le tracé des circuits (aliments propres, vaisselle sale) et la détection de leurs croisements, selon la décision 2 de `DECISIONS.md`.
