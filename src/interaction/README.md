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

## Les circuits (jalon 3)

`circuits.h` lit les deux circuits dans `circuits.txt` : une ligne par poste, dans l'ordre du parcours (`circuit poste x_cm y_cm mesure`). Le segment i va du poste i au poste i+1. `TrouverCroisements` compare chaque segment propre à chaque segment sale et rend tous les croisements, avec leur type. Une position inconnue s'écrit `? ?` : tant qu'il en reste une, aucun croisement n'est calculé (`-1`). Une position saisie mais non mesurée (`mesure = non`) donne un résultat provisoire. Un poste commun aux deux circuits doit avoir la même position dans les deux. Une ligne fautive est refusée avec son numéro et la raison.

**Au 16 décembre 2026, `circuits.txt` ne contient aucune position** : le trajet des aliments et de la vaisselle n'a pas été observé (voir `docs/PIECE.md`). L'ordre des postes y est une hypothèse, écrite comme telle.

`test_circuits.cpp` vérifie la lecture, les refus et la recherche des croisements, puis lit `circuits.txt` ; il se lance depuis ce dossier :

```bash
clang++ -std=c++17 -Wall -Wextra test_circuits.cpp -o test_circuits && ./test_circuits
```

Il doit afficher `38 verifications, 0 echec(s)`.

## Positions de substitution (19 décembre 2026)

`circuits.txt` contient maintenant des positions de **substitution**, marquées `non` : ce ne sont pas des mesures. Le réfrigérateur et la table de cuisine reprennent le centre de leur meuble dans `src/piece/objets.txt` ; la réception, le comptoir et la plonge sont placés dans la pièce de 445 x 160 cm, hors des meubles. Avec ces positions, la recherche trouve un croisement :

```
propre table_cuisine -> comptoir / sale comptoir -> plonge : poste commun
```

C'est l'hypothèse de `docs/PIECE.md` (le comptoir est dans les deux circuits) ; le résultat reste provisoire tant que les positions ne sont pas mesurées.

## L'annonce du premier croisement sur le panneau (jalon 4)

`annonce.h` écrit le texte du panneau à partir du résultat de `TrouverCroisements` : au plus quatre lignes de 18 caractères, en majuscules et sans accent, que la police du panneau (`src/interface/panneau.h`) sait dessiner. Avec les positions de substitution de `circuits.txt`, le panneau dit :

```
CROISEMENT 1/1
POSTE COMMUN
A COMPTOIR
POSITIONS ESTIMEES
```

La première ligne donne le rang du croisement annoncé et leur nombre, la deuxième son type (décision 2), la troisième le poste où il a lieu (« VERS » le poste le plus proche pour un croisement franc). La dernière ligne reste tant qu'une position n'est pas mesurée. Sans croisement : `AUCUN CROISEMENT` ; avec une position `? ?` : `POSTES NON PLACES`. 18 caractères donnent un panneau d'environ 1,65 m, moins que les 1,97 m que couvre le champ de 64 degrés à 1,58 m du mur (14 caractères = 1,28 m, MESURES.md, jalon 3).

Le poste de cuisine s'appelle maintenant `PosteCuisine` : `panneau.h` a déjà un `vr20::Poste` (la place du visiteur), et `main.cpp` inclut les deux.

`test_annonce.cpp` vérifie les cinq types, le cas sans croisement, la position manquante, un nom trop long, que chaque caractère existe dans la police du panneau, et le vrai `circuits.txt` :

```bash
clang++ -std=c++17 -Wall -Wextra test_annonce.cpp -o test_annonce && ./test_annonce
```

Il doit afficher `47 verifications, 0 echec(s)`.

## Déplacer un poste, recalculer, sauvegarder (`sauvegarde.h`, jalon 5)

- `DeplacerPoste` change la position d'un poste. Un poste qui est dans les deux circuits (le comptoir) bouge des deux côtés : sinon `LireCircuits` refuserait la sauvegarde. Une position hors de la pièce est refusée et rien ne bouge. Un poste déplacé dans le simulateur reste `mesure = non`.
- `Recalculer` refait la recherche des croisements et le texte du panneau après un déplacement.
- `EcrireCircuits` écrit les circuits au format de `circuits.txt` ; `LireCircuits` relit les mêmes postes (nom, position, `? ?`, mesure). `SauverCircuits` écrit d'abord un `.tmp`, puis le met à la place du fichier : l'ancien n'est pas perdu si l'écriture échoue. On sauvegarde dans un autre fichier (`circuits_sauve.txt`) : `circuits.txt` garde ses commentaires.

Exemple vérifié par le test : la plonge passe de (215, -30) à (0, 60), et le trajet de la vaisselle coupe deux trajets des aliments. Le panneau passe de `CROISEMENT 1/1` à `CROISEMENT 1/3` / `CROISEMENT FRANC`. Quand la plonge revient, on retrouve l'annonce de départ. Ces positions sont des cas d'essai, pas des cotes.

`test_sauvegarde.cpp` vérifie aussi un aller-retour écriture puis relecture après chaque déplacement, un poste sans position, un texte trop petit, et l'écriture d'un vrai fichier, y compris par-dessus un ancien :

```bash
clang++ -std=c++17 -Wall -Wextra test_sauvegarde.cpp -o test_sauvegarde && ./test_sauvegarde
```

Il doit afficher `89 verifications, 0 echec(s)`.

## À venir

Mesurer au ruban les positions des postes et passer `mesure` à `oui`. Dans `main.cpp` : une touche pour déplacer un poste visé, le panneau mis à jour aussitôt, et la sauvegarde avec celle de la pièce (à voir avec Martial).

## sauvegarde_meubles.h : garder et recharger l'arrangement des meubles (jalon 5)

Enregistre, pour chaque meuble, son nom, la position de son centre (en mètres, 9 chiffres significatifs) et ses quarts de tour, dans un fichier texte `VERSION 1 / meuble nom x z quarts / FIN n`. Les dimensions restent dans `objets.txt`. Le chargement est tout ou rien : un fichier abîmé laisse la scène intacte et dit la ligne et la raison (voir `DECISIONS.md`, décision 7).

- `EcrireMeubles` et `LireMeubles` travaillent sur du texte ; `SauverMeubles` écrit un `.tmp` puis remplace le fichier ; `ChargerMeublesFichier` lit un fichier (absent : rien d'anormal au premier lancement).
- Test : `test_sauvegarde_meubles.cpp` (aller-retour exact, fichier, 15 fichiers cassés, fins de ligne Windows). Compiler : `clang++ -std=c++17 -Wall -Wextra -I src/interaction src/interaction/test_sauvegarde_meubles.cpp -o test_sauvegarde_meubles`, puis lancer l'exécutable dans un dossier de travail (il crée puis efface `essai_arrangement.txt`).
