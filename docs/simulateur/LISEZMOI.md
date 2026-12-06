# Captures du simulateur

`oeil_gauche.png` et `oeil_droit.png` : les deux yeux à l'image 300, depuis la position de départ, dans la pièce vide de substitution (600 x 400 x 280 cm, pas les dimensions de la cantine). La pièce a un sol, quatre murs et un plafond. Un mètre virtuel de 1,00 m, en dix segments rouges et blancs de 10 cm, est posé au sol et debout contre le mur du fond, pour juger l'échelle à l'oeil. L'objet cyan vient de la démo d'origine et n'a aucun lien avec la cantine. Les deux images diffèrent légèrement : c'est l'écart entre les yeux.

`temps_image_martial.txt` : première mesure du temps d'image, pièce sans plafond ni mètre. `temps_image_martial_2.txt` : deuxième mesure, pièce avec plafond et mètre (la version actuelle du programme). Machine : Martial, DirectX 11, Intel HD Graphics 630. Voir `MESURES.md`.

## Réglage de l'écart entre les yeux

`ipd_20mm_gauche.png`, `ipd_20mm_droit.png`, `ipd_120mm_gauche.png` et `ipd_120mm_droit.png` : mêmes réglages que ci-dessus, avec `NK_XR_SIM_IPD=0.020` puis `0.120` (en mètres). À comparer **par paire** : la tête s'anime, donc la vue diffère d'un essai à l'autre. Dans chaque paire, l'objet cyan de la démo se décale horizontalement entre l'oeil gauche et l'oeil droit. Relevé à l'oeil sur les images, donc approximatif : environ 22 pixels à 20 mm et environ 127 pixels à 120 mm, soit à peu près six fois plus pour un écart six fois plus grand. Sur les captures par défaut (`oeil_gauche.png` et `oeil_droit.png`), le décalage est d'environ 67 pixels, ce qui correspondrait à un écart de l'ordre de 63 mm : c'est une estimation, pas une valeur lue dans le programme. Le mètre virtuel n'est visible que sur la paire à 20 mm, de façon partielle.
