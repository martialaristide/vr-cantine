# Décisions

## Décision 1 : comment mesurer la pièce (6 décembre 2026)

- **Problème :** obtenir des cotes fiables de la cantine pour construire la pièce à l'échelle.
- **Option A :** l'application de distance par caméra utilisée le 4 décembre sur un téléphone Android.
- **Option B :** un mètre ruban ou, à défaut, l'application Mesure de l'iPhone, testée d'abord sur une longueur connue (une feuille A4).
- **Choix :** option B.
- **Raison :** avec l'option A, les 12 lectures du 4 décembre se contredisent (fenêtre : 5,74 puis 19,85 une seconde plus tard ; comptoir : 762,00). Avec l'option B, on peut vérifier l'outil sur une longueur connue et écrire son erreur.
- **Conséquence :** les 12 lectures sont gardées dans `MESURES.md` comme essais écartés. Le premier jalon n'a aucune cote valide, et `PIECE.md` le dit.

## Décision 2 : ce qu'on appelle un croisement (6 décembre 2026)

Proposition d'Aristide, validée par Patrick le 7 décembre 2026.

- **Problème :** décider quand le circuit des aliments propres et celui de la vaisselle sale sont considérés comme se croisant.
- **Option A :** seulement le croisement franc, où deux segments se traversent en un point intérieur à chacun.
- **Option B :** tout point commun entre un segment d'un circuit et un segment de l'autre. Cela couvre le croisement franc, l'extrémité qui touche l'autre segment, les tronçons alignés qui se superposent et le poste commun.
- **Choix :** option B, avec un type enregistré pour chaque cas : franc, contact, superposition, poste commun.
- **Raison :** en hygiène, un endroit où le propre et le sale se rejoignent pose problème même sans traversée. Le calcul se fait avec des produits vectoriels sur des coordonnées entières en centimètres : le résultat est exact, sans tolérance à régler.
- **Conséquence :** l'interface pourra distinguer les types. Les coordonnées devront venir de vraies cotes mesurées.

## Décision 3 : le mode de déplacement (11 décembre 2026)

Validée par Patrick le 13 décembre 2026, avec la limite écrite plus bas : le choix vient du cours et doit encore être vérifié à l'essai de la personne servie.

- **Problème :** comment la personne servie se déplace dans une zone de 4,45 m sur 1,60 m, alors qu'elle n'a jamais mis de casque.
- **Option A :** le déplacement continu au stick (aux flèches dans le simulateur), comme dans la démo d'origine, qui avance à 2,5 m/s.
- **Option B :** la téléportation. On vise un point libre du sol et on déclenche : l'écran passe au noir en 0,12 s, la tête arrive, l'écran revient en 0,12 s. Le déplacement a lieu pendant que l'écran est noir.
- **Choix :** option B, par défaut. L'option A reste disponible avec `VR20_DEPLACEMENT=continu`.
- **Raison :** avec l'option A, l'image bouge sans que le corps bouge, et les démarrages et arrêts sont des accélérations que l'œil voit ; le tableau de risque du cours classe l'accélération et la rotation parmi les mouvements les plus risqués. À 2,5 m/s, on traverse la pièce en moins de 2 secondes. Avec l'option B, aucune image ne glisse. La personne servie est la plus exposée, puisqu'elle n'a jamais porté de casque.
- **Limite :** ce choix s'appuie sur le cours, pas sur une mesure de confort. Il n'a été essayé sur aucune personne. Il sera vérifié à l'essai de la personne servie.
- **Conséquence :** la téléportation est refusée dans un meuble, à moins de 20 cm d'un mur, ou pendant qu'on tient un meuble.

## Décision 4 : où poser le panneau de consignes et comment le tailler (14 décembre 2026)

Proposition d'Aristide, à relire par Patrick.

- **Problème :** dire à la personne servie quoi faire (saisir, tourner, aller) avec un texte qu'elle peut lire, dans une zone de 4,45 m sur 1,60 m, alors qu'elle n'a jamais mis de casque.
- **Option A :** un panneau ancré au corps : il suit la position de la tête, pas son orientation, comme une ceinture d'outils.
- **Option B :** un panneau ancré au monde, dans la scène, sur le mur du fond (en z = -0,78 m), centré à 1,70 m de hauteur.
- **Choix :** option B.
- **Raison :** la consigne décrit le lieu, et le cours réserve l'ancrage au monde aux informations du lieu. La zone ne fait que 1,60 m de large : un panneau posé à 1,5 m devant la personne, dans la direction de son regard, serait derrière un mur dès qu'elle regarde de côté. Le simulateur donne la tête et la main, pas le corps : un ancrage au corps aurait dû deviner une orientation qu'on ne mesure pas. Et dans la scène plutôt qu'en couche : un panneau accroché à un mur doit être caché par ce qui passe devant lui et ne plus être vu hors de la pièce, ce qu'une couche, toujours devant, ne sait pas faire.
- **La taille n'est pas choisie à l'œil :** la lettre doit couvrir 20 pixels de la place de lecture la plus lointaine, avec la densité réelle de l'œil lue au lancement ; le programme calcule `2 d tan(A / 2)` avec `A = 20 / densité` et garde la plus grande des deux valeurs, celle-ci et `d / 57`. Les chiffres obtenus sont dans `MESURES.md`.
- **Limites :** le panneau ne se lit que si l'on regarde le mur du fond ; vu de dos ou à moins de 50 cm, le programme le dit à l'écran. La police est de 5 x 7 cases, en majuscules sans accent. Ce choix n'a été essayé sur aucune personne : il sera vérifié à l'essai de la personne servie. Le casque réel n'a pas été testé, seulement le simulateur.
- **Conséquence :** le texte se modifie dans `src/piece/panneau.txt` sans recompiler, avec quatre lignes et cent caractères au plus.

## Décision 5 : un rayon ou trois pour l'occlusion du son (14 décembre 2026)

Proposition d'Aristide, à relire par Patrick.

- **Problème :** décider quand un meuble cache la source sonore, et de combien baisser le son.
- **Option A :** un seul rayon de l'auditeur à la source : le son est caché ou il ne l'est pas.
- **Option B :** trois rayons (vers la source, puis décalés de 30 cm en x et en z) : l'occlusion vaut le nombre de rayons bloqués divisé par trois.
- **Choix :** option B.
- **Raison :** avec un rayon, le son saute dès que la tête passe le bord d'un meuble, et c'est faux : une partie du son contourne le bord. Avec trois rayons, la transition se fait en quatre paliers (0, un tiers, deux tiers, un), ce qui n'est pas continu mais acceptable. Seuls les meubles cachent la source ; les murs de la pièce ne comptent pas.
- **Limite :** l'effet sur le son se juge à l'oreille, et n'a été essayé par personne d'autre que nous.
- **Conséquence :** le moteur audio reçoit l'occlusion à chaque image, et le journal du programme écrit chaque changement de palier.

