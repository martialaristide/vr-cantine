# Mesures

**Au 12 décembre 2026 : vingt-deux cotes valides**, prises au mètre ruban (tableau ci-dessous). Les 12 lectures du 4 décembre restent plus bas comme essais écartés, avec la raison : elles ne servent à construire aucune pièce.

## Cotes valides

Les mesures ont été prises par Martial. Un camarade de classe, qui était servi à la cantine ce jour-là, a tenu le mètre ruban pour certaines d'entre elles. Le tableau ne dit pas laquelle : la colonne « Par qui » nomme celui qui a lu et noté la valeur.

| Quoi | Valeur | Unité | Outil | Par qui | Date |
| --- | --- | --- | --- | --- | --- |
| Largeur de la porte | 168 | cm | mètre ruban | Martial | 11/12/2026 |
| Hauteur de la porte | 222 | cm | mètre ruban | Martial | 11/12/2026 |
| Hauteur sous plafond | 339 | cm | mètre ruban | Martial | 11/12/2026 |
| Largeur de la partie restaurant | 445 | cm | mètre ruban | Martial | 11/12/2026 |
| Table de restaurant : longueur | 138 | cm | mètre ruban | Martial | 11/12/2026 |
| Table de restaurant : largeur | 59 | cm | mètre ruban | Martial | 11/12/2026 |
| Table de restaurant : hauteur | 74 | cm | mètre ruban | Martial | 11/12/2026 |
| Table de cuisine : longueur | 247 | cm | mètre ruban | Martial | 11/12/2026 |
| Cuisine et plonge : profondeur | 160 | cm | mètre ruban | Martial | 11/12/2026 |
| Cuisine et plonge : largeur | 445 | cm | mètre ruban | Martial | 11/12/2026 |
| Table de cuisine : largeur | 60 | cm | mètre ruban | Martial | 11/12/2026 |
| Table de cuisine : hauteur | 90 | cm | mètre ruban | Martial | 11/12/2026 |
| Réfrigérateur : largeur | 48 | cm | mètre ruban | Martial | 11/12/2026 |
| Réfrigérateur : longueur | 48 | cm | mètre ruban | Martial | 11/12/2026 |
| Réfrigérateur : hauteur | 141 | cm | mètre ruban | Martial | 11/12/2026 |
| Étagère : longueur | 138 | cm | mètre ruban | Martial | 11/12/2026 |
| Étagère : largeur | 60 | cm | mètre ruban | Martial | 11/12/2026 |
| Étagère : hauteur | 90 | cm | mètre ruban | Martial | 11/12/2026 |
| Congélateur coffre : longueur | 130 | cm | mètre ruban | Martial | 11/12/2026 |
| Congélateur coffre : largeur | 80 | cm | mètre ruban | Martial | 11/12/2026 |
| Congélateur coffre : hauteur | 76 | cm | mètre ruban | Martial | 11/12/2026 |
| Salle restaurant : longueur (porte au mur du fond) | 540 | cm | mètre ruban | Martial | 11/12/2026 |

## Essais écartés (4 décembre 2026)

Outil : application de distance par caméra, sur un téléphone Android. Chaque valeur est recopiée de la capture d'écran. L'unité affichée est « mètre ».

| Heure | Valeur affichée | Point visé (d'après la capture) | Pourquoi écarté |
| --- | --- | --- | --- |
| 17:08:39 | 69,62 | porte vitrée de l'entrée | incohérente avec les lignes 17:08:46 et 17:09:00 |
| 17:08:46 | 1,04 | porte vitrée de l'entrée | même cadrage que la ligne précédente, valeur environ 67 fois plus petite |
| 17:08:49 | 9,63 | sol devant l'entrée | seul point visé au sol, mais non vérifiable |
| 17:09:00 | 57,48 | porte vitrée de l'entrée | incohérente avec les lignes précédentes |
| 17:10:08 | 5,74 | fenêtre à barreaux | incohérente avec la ligne suivante |
| 17:10:09 | 19,85 | fenêtre à barreaux | une seconde après la ligne précédente, même cadrage |
| 17:11:02 | 17,79 | fenêtre à barreaux | incohérente avec les lignes voisines |
| 17:11:07 | 35,01 | fenêtre à barreaux | une salle de cantine ne fait pas cette taille |
| 17:11:43 | 26,19 | mur rayé | taille impossible pour ce mur |
| 17:11:58 | 762,00 | comptoir | valeur impossible |
| 17:12:15 | 17,57 | mur du coin de rangement | taille impossible pour ce mur |
| 17:12:35 | 103,68 | porte vitrée, vue depuis la salle | valeur impossible |

**Pourquoi on les écarte.** Pour un même objet, avec un cadrage presque identique, la valeur est multipliée par plus de 3 en une seconde (fenêtre : 5,74 puis 19,85) ou divisée par environ 67 en sept secondes (porte : 69,62 puis 1,04). Une application de ce type calcule probablement la distance à partir de la hauteur du téléphone et de son inclinaison, ce qui n'a de sens que pour un point au sol : c'est une hypothèse, que nous n'avons pas vérifiée. Dans tous les cas, des valeurs qui se contredisent ne sont pas des mesures.

## Temps d'image

Temps d'image : voir la section « Temps d'image : mesure de Martial » plus bas. Mesure de Patrick : voir la section « Temps d'image : mesure de Patrick » plus bas.

## Méthode prévue pour la seconde visite

- Outil : mètre ruban, sinon application Mesure de l'iPhone, testée d'abord sur une feuille A4 (29,7 cm) pour noter l'erreur.
- Origine : un coin de la pièce. Axe x le long du mur le plus long, axe y le long de l'autre mur. Toutes les positions en cm à partir de ce coin.
- Chaque ligne du tableau « Cotes valides » indique : quoi, valeur, unité, outil, qui, date. Une valeur provisoire est marquée « provisoire », une valeur déduite « calculée » avec sa formule, une valeur absente « non mesuré ».

## Temps d'image : mesure de Martial (6 décembre 2026)

Mesuré par `src/piece/main.cpp`, simulateur NKXR, DirectX 11, Release, Windows, carte Intel HD Graphics 630. Résultat brut dans `docs/simulateur/temps_image_martial.txt` (780 images après 120 d'échauffement).

| grandeur | médiane | moyenne | max | min |
|---|---|---|---|---|
| intervalle entre deux images (ms) | 33,048 | 27,302 | 382,868 | 2,497 |
| travail de l'image (ms) | 32,157 | 26,175 | 49,842 | 2,285 |

La médiane de l'intervalle correspond à environ 30 images par seconde. **La pièce utilisée mesure 6,00 x 4,00 x 2,80 m : ce sont des valeurs de substitution, pas les dimensions de la cantine.** Une seule exécution a été retenue. La mesure de Patrick reste à faire sur sa machine.

## Tableau des membres (format du jalon 1)

| Membre | Machine | Méthode | Date | Temps d'image moyen |
|--------|---------|---------|------|---------------------|
| Aristide | Intel(R) Core(TM) i7-7700HQ CPU @ 2.80GHz, Intel HD Graphics 630, Microsoft Windows 10 Professionnel | simulateur NKXR, DirectX 11, Release, 780 images après 120 d'échauffement, une exécution ; temps de travail de l'image | 06/12/2026 | 26,175 ms (intervalle entre images : 27,302 ms) |
| Patrick | Intel(R) Core(TM) i5-2450M CPU @ 2.50GHz, AMD Radeon HD 7400M Series et Intel HD Graphics 3000, Microsoft Windows 10 Famille | simulateur NKXR, DirectX 11, Release, 780 images après 120 d'échauffement, une exécution ; scène du jalon 2 (cuisine 4,45 x 1,60 x 3,39 m, cinq meubles) | 13/12/2026 | 206,835 ms (intervalle entre images : 207,413 ms) |

## Deuxième exécution : scène avec plafond et mètre virtuel (6 décembre 2026)

Même machine, même méthode, mais avec la version actuelle du programme (plafond et mètre virtuel ajoutés). Résultat brut dans `docs/simulateur/temps_image_martial_2.txt` (780 images après 120 d'échauffement).

| grandeur | médiane | moyenne | max | min |
|---|---|---|---|---|
| intervalle entre deux images (ms) | 33,391 | 37,709 | 454,404 | 1,757 |
| travail de l'image (ms) | 33,065 | 36,427 | 116,056 | 1,569 |

Les deux exécutions diffèrent surtout par la moyenne (le travail passe de 26,175 à 36,427 ms) et les valeurs maximales, alors que les médianes restent proches (environ 33 ms). Nous ne savons pas encore pourquoi : c'est une observation, pas une explication. Nous n'avons que deux exécutions, donc aucune conclusion sur la variabilité.

| Membre | Machine | Méthode | Date | Temps d'image moyen |
|--------|---------|---------|------|---------------------|
| Aristide (2e exécution, scène avec plafond et mètre) | même machine que ci-dessus | même méthode, version actuelle du programme | 06/12/2026 | 36,427 ms (intervalle entre images : 37,709 ms) |

## Temps d'image : mesure de Patrick (13 décembre 2026)

Mesuré par `src/piece/main.cpp`, simulateur NKXR, DirectX 11, Release, Windows 10 Famille, processeur Intel Core i5-2450M. La machine a deux cartes graphiques (AMD Radeon HD 7400M et Intel HD Graphics 3000) ; le journal du programme ne dit pas laquelle a servi. Résultat brut dans `docs/simulateur/temps_image_patrick.txt` (780 images après 120 d'échauffement).

| grandeur | médiane | moyenne | max | min |
|---|---|---|---|---|
| intervalle entre deux images (ms) | 207,882 | 207,413 | 220,483 | 182,687 |
| travail de l'image (ms) | 207,270 | 206,835 | 219,603 | 182,482 |

La médiane de l'intervalle correspond à environ 4,8 images par seconde. Une seule exécution. **Cette mesure ne se compare pas directement à celles de Martial** : la scène n'est pas la même (zone cuisine mesurée de 4,45 x 1,60 x 3,39 m avec les cinq meubles du jalon 2, contre la pièce vide de substitution de 6,00 x 4,00 x 2,80 m) et la machine est plus ancienne. Pour comparer, il faudrait mesurer la même version du programme sur les deux machines.

## Jalon 3 : panneau et son placé (19 décembre 2026)

Mesuré par `src/piece/main.cpp` (simulateur NKXR, DirectX 11, Release, kit R3D 1.1.0, compilé avec le llvm-mingw de NKCode), pièce de 5,40 x 1,60 x 3,39 m, cinq meubles mesurés, tête au centre à 1,70 m. Essais du 19 décembre 2026, de 21 h 45 à 22 h 10. Journal brut : `docs/simulateur/jalon3_journal_programme.txt` (dernier essai).

| grandeur | valeur | origine |
|---|---|---|
| densité de l'œil | 9,9 pixels par degré (639 pixels sur 64,3 degrés) | lue par le programme |
| place de lecture la plus lointaine | 2,86 m du panneau | calculée par le programme (coin de la zone de téléportation) |
| hauteur de lettre choisie | 100,3 mm | calculée (20 pixels demandent 100,3 mm ; la règle distance / 57 demande 50,1 mm) |
| pixels couverts par une lettre à cette place | 20,0 | calculé par le programme, verdict LISIBLE |
| panneau | 2,65 x 0,47 m, 283 pavés, centre en x = 0,00, y = 1,70, z = -0,78 m | construit par le programme |
| temps d'image (280 images) | médiane 49,906 ms, moyenne 45,655 ms, max 84,854 ms, min 31,425 ms | mesuré |
| travail de l'image (280 images) | médiane 49,476 ms, moyenne 45,072 ms, max 83,702 ms, min 30,098 ms | mesuré |

Le son : le journal donne la distance tête - source et le gain attendu par notre modèle (1 / distance, plancher à 1 m). Exemples du dernier essai : 1,03 m, gain 0,975 ; 1,55 m, 0,647 ; 2,07 m, 0,482 ; 5,18 m, 0,193 ; 0,98 m, 1,000. L'occlusion est restée à 0 sur 3 pendant tout l'essai (tête à 1,58 ou 1,70 m, source à 1,00 m : les rayons passent au-dessus des meubles). Aucune téléportation réussie pendant ces essais : le décalage de monde est resté à 0,00, donc l'écoute avec décalage n'a été vérifiée que par les tests, pas en simulateur.

**Ce que l'essai a montré (observations de Martial).**
- Au départ (0,78 m du mur), le texte est lu en entier : « saisir : clic droit maintenu », « tourner : touche R », « aller : clic gauche sur le sol ». La lettre y est très grande.
- Du bout de la pièce (x = -2,35, z = -0,30, à environ 0,5 m du mur), on ne lit que le début ou la fin de chaque ligne : le panneau est plus large que le champ de vision. **Défaut du panneau.** Largeur 2,65 m, pièce profonde de 1,60 m : en vue de face, il ne tient pas dans les 64 degrés du simulateur. La lisibilité à 2,86 m, place pour laquelle la lettre est calculée, n'a pas été essayée par une personne.
- Le son : un bip à intervalle régulier est entendu ; il s'affaiblit quand on s'éloigne. Le ronflement grave n'est pas entendu (petits haut-parleurs).
- Avec les touches ZQSD, la tête est sortie de la pièce (z jusqu'à -2,96 et x jusqu'à 4,54, pour une pièce de x ±2,70 et z ±0,80) : le déplacement libre du simulateur ne s'arrête pas aux murs. Seule la téléportation en tient compte.

La densité de 9,9 pixels par degré est celle de la fenêtre du simulateur, pas celle d'un casque. Nous ne savons pas quelle part du temps d'image vient du panneau : non mesuré.

### Correctif du texte du panneau (19 décembre 2026, 22 h 16 à 22 h 25)

| grandeur | valeur | origine |
|---|---|---|
| texte | 4 lignes, 53 caractères, 14 caractères au plus par ligne | `src/piece/panneau.txt` |
| panneau | 1,28 x 0,62 m, 205 pavés, centre en x = 0,00, y = 1,70, z = -0,78 m | construit par le programme |
| position de lecture | z = 0,80 m puis z = 0,78 m (deux essais), à environ 1,58 m du panneau, de face | journal du programme |
| largeur angulaire du panneau à cette distance | environ 44 degrés | calculée à partir de la largeur et de la distance, non mesurée à l'écran |
| pixels par lettre à cette distance | environ 36 | calculé, proportionnel à l'inverse de la distance (20,0 pixels à 2,86 m) |
| son à cette position | distance à la source 1,54 et 1,55 m, gain attendu 0,649 et 0,643, occlusion 0/3 | calculé par le programme |
| ce que Martial lit | « Clics : souris », « droit : saisir », « R : tourner », « gauche : aller » | observation de Martial, texte recopié de mémoire |

Journal brut : `docs/simulateur/jalon3_essai_texte_court.txt` (dernier essai). La lecture à 2,86 m, de biais, n'a pas été essayée.

## Jalon 4 : hauteur des lettres du panneau mesurée à l'écran (22 décembre 2026)

Suite de la remarque du jalon 3 : confirmer par une mesure à l'écran le calcul de la hauteur des lettres. Deux captures du simulateur (image 200, tête figée par `NK_XR_SIM_POSE`, œil gauche, 639 x 712 pixels), puis `docs/simulateur/mesure_lettre.py` compte les pixels : une lettre est une composante connexe plus claire que le fond, et la hauteur est le 90e centile des hauteurs dans chaque tranche du panneau. Incertitude : environ 1 à 2 pixels, les bords des lettres étant adoucis par le filtrage de l'image.

| pose (x, y, z en m, cap) | distance au centre du panneau | hauteur calculée | hauteur mesurée (gauche / centre / droite) | largeur mesurée d'une lettre |
|---|---|---|---|---|
| 0 ; 1,6 ; 0,78 ; face au panneau | 1,56 m | environ 36 px | 34 / 34 / 34 px | 24 px |
| -2,35 ; 1,6 ; 0,78 ; cap -56,4 degrés | 2,82 m | environ 20 px | 23 / 20 / 18 px | 10 / 8 / 6 px |

La hauteur calculée vaut 100,4 mm divisés par la distance, convertis en degrés, fois 9,9 pixels par degré. Captures : `docs/simulateur/jalon4_panneau_1m58_{L,R}.png` et `docs/simulateur/jalon4_panneau_coin_{L,R}.png`.

- Au centre du panneau, vu du coin, la mesure (20 px) confirme le calcul (20 px).
- De face à 1,56 m, la mesure (34 px) est plus petite que le calcul (environ 36 px) : écart d'environ 6 %, **non expliqué**.
- Du coin, la lettre perd de la hauteur du côté éloigné du panneau : 18 px à droite, sous les 20 px visés. Le calcul est fait pour une distance, pas pour toute la largeur du panneau.
- Vue de biais (56 degrés par rapport à la normale du mur), la lettre ne mesure plus que 6 à 10 pixels de large contre 24 de face. Le calcul ne porte que sur la hauteur : il ne dit rien de cette perte de largeur.
- La pose du coin est à 2,82 m du centre du panneau, pas à 2,86 m, la place de référence du programme.
- Non fait : lecture de ces captures par une personne, essai dans un casque réel. Ces pixels sont ceux de la fenêtre du simulateur.
