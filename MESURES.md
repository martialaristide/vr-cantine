# Mesures

**Au 12 décembre 2026 : vingt-deux cotes valides**, prises au mètre ruban (tableau ci-dessous). Les 12 lectures du 4 décembre restent plus bas comme essais écartés, avec la raison : elles ne servent à construire aucune pièce.

## En bref : avant et après (jalon 4)

Chiffres repris des sections « Jalon 4 » plus bas, avec leurs conditions et leurs limites. Les millisecondes de deux machines ne se comparent pas : celle de Patrick est beaucoup plus lente que la mienne.

| Mesure (simulateur NKXR, DirectX 11, Release, 2 yeux) | Machine | Avant | Après | Écart |
| --- | --- | --- | --- | --- |
| Ombres coupées par défaut, moyenne | Martial | 36,8 ms (environ 27 images/s) | 27,9 ms (environ 36 images/s) | −8,9 ms (−24 %) |
| Ombres coupées par défaut, médiane | Martial | 34,61 et 36,54 ms | 29,03 et 29,28 ms | −6,4 ms (−18 %) |
| Ombres coupées par défaut, moyenne | Patrick | 271,9 ms (3,7 images/s) | 197,1 ms (5,1 images/s) | −74,8 ms (−28 %) |
| Coût du second œil, médianes appariées | Martial | 1 œil : 18,97 à 19,90 ms | 2 yeux : 33,77 à 37,61 ms | +14,8 à +18,0 ms |
| Coût du second œil, médianes | Patrick | 1 œil : 89 ms | 2 yeux : 177 ms | environ ×2 |

Limites : les mesures dérivent vers le haut quand la machine chauffe (série 9 et partie « Dérive » de chaque section), les images se calent sur 33,3 ms avec la vsync, et aucun casque réel n'a été essayé.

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

## Jalon 4 : coût de la stéréo et une optimisation (22 décembre 2026)

**Conditions.** Simulateur NKXR, kit R3D 1.1.0, DirectX 11 (`VR20_API=dx11`), pièce 540 x 160 x 339 cm, 5 meubles, panneau et son. Tête figée par `NK_XR_SIM_POSE=0,0,0,1.6,0.78` (face au panneau) : la scène est la même à chaque image. Vue moniteur en un œil plein écran (`NK_XR_SPECTATOR=1`) pour que l'affichage coûte pareil à un œil et à deux. Les 120 premières images sont écartées. Les essais sont alternés (ou en miroir) pour que la dérive de la machine touche les conditions de la même façon. Carte graphique de la machine : non relevée. Tout est dans `docs/simulateur/jalon4_stereo.txt` (8 séries, sorties brutes du programme). Les réglages ajoutés pour mesurer sont décrits dans `src/piece/README.md`.

### 1. Coût de la stéréo

Avec la vsync de la fenêtre active, les médianes tombent sur des multiples de la période d'un écran à 60 Hz : 16,67 ms à un œil et 33,33 ms à deux yeux (série 1, 1380 images, moyennes 17,5 / 18,1 / 18,6 ms à un œil et 33,5 / 35,2 / 36,2 ms à deux yeux). Deux yeux ne tiennent donc plus les 60 images par seconde. La coupure de la vsync du périphérique (`VR20_VSYNC=0`) lève cet arrondi (série 4, 2880 images, trois essais alternés) :

| | essai 1 | essai 2 | essai 3 |
|---|---|---|---|
| 1 œil, médiane (moyenne) | 18,97 (19,10) | 19,48 (19,74) | 19,90 (20,36) |
| 2 yeux, médiane (moyenne) | 33,77 (35,83) | 37,46 (38,37) | 37,61 (39,90) |
| écart des médianes appariées | +14,8 | +18,0 | +17,7 |

Le second œil coûte donc presque autant que le premier : 15 à 18 ms de plus par image. Découpage (séries 3 et 4) : l'enregistrement des commandes avant `Present` passe d'environ 1,3 ms (1 œil) à 2,4 à 3,1 ms (2 yeux). Presque tout le reste est dans `Present` et `EndFrame` : 17,4 à 18,3 ms à un œil, 30,9 à 35,1 ms à deux yeux (vsync coupée).

Non expliqué : la dérive des mesures vers le haut au fil d'une série (de 2 à 5 ms en moyenne) ; le retour de médianes à 33,3 ms dans les conditions A à D de la série 6 malgré la vsync coupée ; la part du GPU dans `Present` et `EndFrame`, faute de chronomètre GPU.

### 2. Une optimisation, mesurée avant et après

Hypothèse 1 (écartée) : le simulateur utilise la configuration de rendu « jeu » du kit, plus lourde que le profil prévu pour le casque (SSAO et bloom coupés, ombres 1024 sur 2 cascades). Série 5 (3 paires) : le profil VR n'a pas accéléré l'image (médianes +1,1 / +0,7 / +8,3 ms, moyennes +3,2 / +2,5 / +2,9 ms) et il change 50,9 % des pixels de l'image (rendu plat, sans assombrissements doux). Abandonné.

Recherche par coupure (série 6, ordre en miroir, moyennes des deux essais) : profil simulateur 36,5 ms ; profil VR 38,2 ms ; profil VR sans TAA 31,9 ms ; profil VR sans ombres 30,5 ms ; profil VR sans TAA ni ombres 23,9 ms. Les médianes de ces conditions sont presque toutes collées à 33,3 ms et ne permettent pas de les classer.

Optimisation retenue : **couper les ombres dans le simulateur** en gardant le reste du profil (série 7, ordre A F F A). Sans ombres, les moyennes sont de 27,4 et 27,9 ms, contre 35,4 et 37,3 ms avec. Sur la vue de face et sur la vue A (depuis le bout gauche), l'image est **identique pixel pour pixel** avec et sans ombres (0,00 % de pixels différents, écart maximal 0). Le panneau garde sa hauteur de lettre : 34 pixels.

Vérification après le changement du défaut dans le code (série 8, ordre en miroir, 880 images) :

| | essai 1 | essai 2 |
|---|---|---|
| avant (`NK_XR_SHADOW=1`), médiane (moyenne) | 34,61 (36,35) ms | 36,54 (37,27) ms |
| après (nouveau défaut), médiane (moyenne) | 29,03 (27,08) ms | 29,28 (28,76) ms |

Gain : 8,9 ms sur la moyenne (36,8 à 27,9 ms, soit −24 %), 6,4 ms sur la médiane (−18 %). En images par seconde, calculées à partir des moyennes : environ 27 avant, 36 après. Cela reste loin de 60 images par seconde (16,7 ms).

**Limites.** Deux vues seulement ont été comparées : pas de meuble en main, pas de vue du sol près d'un meuble. Je n'ai pas vérifié pourquoi couper les ombres ne change aucun pixel. Casque réel : non essayé (les ombres sont gardées quand un casque est lié). Les temps valent pour la fenêtre du simulateur de cette machine.

### 3. Dérive des mesures et images calées sur 33,3 ms (série 9, 22 décembre 2026)

**Machine.** Intel HD Graphics 630 (carte intégrée au processeur), pilote 31.0.101.2140, ordinateur sur secteur. Plan d'énergie : « Utilisation normale » (mode équilibré, relevé avec `powercfg`). Température et fréquences : non mesurées.

**Dérive.** Six essais de suite avec ombres (2 yeux, 880 images chacun) : moyennes 32,33 / 33,51 / 33,97 / 34,76 / 35,39 / 35,53 ms, soit +3,2 ms. Après 3 minutes de repos, l'essai suivant donne 33,90 ms : il redescend de 1,6 ms sans retrouver le premier. La machine ralentit donc quand elle tourne et récupère en partie au repos, ce qui est compatible avec une limite de chaleur ou de puissance (hypothèse, non vérifiée). Le niveau de départ varie aussi d'une séance à l'autre : 32,33 ms au premier essai de la série 9, contre 36,35 et 37,27 ms dans la série 8 plus tôt dans la journée : non expliqué.

**Images calées.** La répartition des intervalles par tranche de 1 ms (ligne `Repartition des intervalles` du journal) montre que, avec les ombres, 313 à 731 images sur 880 (36 % à 83 % selon l'essai) tombent dans la seule tranche de 33 ms, soit deux périodes d'un écran à 60 Hz. Sans les ombres, seules 51 à 93 images (6 % à 11 %) y tombent, et les images se répartissent en deux groupes, de 17 à 23 ms et de 27 à 33 ms. La médiane de 33,3 ms vient donc d'un groupe d'images calé sur l'écran, et non du coût réel : elle ne le mesure pas. La vsync du périphérique est bien coupée (à un œil, des images à 19 ms ne sont pas rallongées à 33,3 ms), mais le mécanisme exact de ce regroupement n'est pas élucidé. Pour comparer des coûts, il faut regarder les moyennes, pas les médianes.

**Gain des ombres revu.** Avec ombres : 34,2 ms (moyenne des moyennes de 7 essais). Sans ombres : 26,6 ms (3 essais, moyennes 26,25 / 26,57 / 26,89). Écart : 7,6 ms (−22 %), cohérent avec les 8,9 ms (−24 %) de la série 8. Les essais sans ombres sont venus après les essais avec ombres, sur une machine plus chaude : la dérive jouait contre le gain, qui n'en est donc pas un effet.

## Jalon 4 : coût de la stéréo et gain des ombres sur la machine de Patrick (27 décembre 2026)

**Machine.** Processeur Intel Core i5-2450M, Windows 10 Famille. Deux cartes graphiques : AMD Radeon HD 7400M Series (pilote 15.201.1151.1008) et Intel HD Graphics 3000 (pilote 9.17.10.4459). Le journal du programme ne dit pas laquelle a servi (`adapterIndex=-1`, choix laissé au pilote) : **carte utilisée non relevée**.

**Conditions.** Mêmes réglages que la série de Martial : pièce 540 x 160 x 339 cm, 5 meubles, panneau et son, DirectX 11, tête figée par `NK_XR_SIM_POSE=0,0,0,1.6,0.78`, `NK_XR_SPECTATOR=1`, `VR20_VSYNC=0`. Différences : le panneau porte l'annonce du croisement (237 pavés au lieu de 205) ; le programme est compilé dans l'espace Nkentseu avec le clang de MSYS2 (et non avec le kit R3D 1.1.0 et le llvm-mingw de NKCode) ; **300 images mesurées par essai** (au lieu de 880 à 2880), car une image dure 10 fois plus longtemps sur cette machine. 120 images d'échauffement écartées. Essais alternés. Sorties brutes : `docs/simulateur/jalon4_stereo_patrick.txt`.

### 1. Coût de la stéréo (un œil contre deux yeux, ombres coupées)

| | essai 1 | essai 2 | essai 3 |
|---|---|---|---|
| 2 yeux, médiane (moyenne) en ms | 176,87 (177,83) | 177,12 (181,80) | 177,67 (185,07) |
| 1 œil, médiane (moyenne) en ms | 89,24 (92,10) | 89,22 (90,52) | 89,22 (89,23) |
| écart des médianes appariées | +87,6 | +87,9 | +88,5 |

Sur cette machine, **le second œil double le temps d'image** : 89 ms à un œil, 177 ms à deux yeux (médianes), soit environ 11 et 5,6 images par seconde. Chez Martial, le second œil ajoute 15 à 18 ms à 19 ms (presque le double aussi). Découpage : l'enregistrement des commandes avant `Present` passe d'environ 8 ms (1 œil) à 12 à 15 ms (2 yeux) ; le reste est dans `Present` et `EndFrame` (environ 80 ms à un œil, 161 à 165 ms à deux yeux). Le travail se passe donc surtout dans le dessin lui-même, et il est proportionnel au nombre d'yeux.

La répartition des intervalles ne s'interprète pas ici : la ligne du journal s'arrête à la tranche de 80 ms, et presque toutes les images sont plus longues.

### 2. L'optimisation de la décision 6 (ombres coupées), avant et après, à deux yeux

Ordre A F F A : avant (`NK_XR_SHADOW=1`), après (nouveau défaut), après, avant.

| | essai 1 | essai 2 |
|---|---|---|
| avant (ombres), médiane (moyenne) en ms | 258,27 (272,81) | 258,33 (271,00) |
| après (sans ombres), médiane (moyenne) en ms | 198,94 (194,92) | 202,70 (199,29) |

Gain : **74,8 ms sur la moyenne** (271,9 à 197,1 ms, soit −28 %), 57 ms sur la médiane (−22 %). En images par seconde (moyennes) : 3,7 avant, 5,1 après. Martial mesurait −24 % (8,9 ms) sur sa machine : en pourcentage, le gain est du même ordre sur les deux machines ; en millisecondes, il est huit fois plus grand sur la mienne.

**Dérive.** Les essais sans ombres de la partie 2 (195 et 199 ms en moyenne) sont plus lents que ceux de la partie 1 (178 à 185 ms), dans les mêmes conditions et 20 minutes plus tard : la machine ralentit en tournant, comme celle de Martial (série 9). L'ordre A F F A répartit cette dérive entre « avant » et « après ».

**Limites.** 300 images par essai seulement ; une seule séance ; carte graphique utilisée inconnue ; pas de vérification à l'image (pixels) sur ma machine ; à 5 images par seconde, la machine reste loin de ce qu'un casque demande (11,1 ms à 90 Hz).
