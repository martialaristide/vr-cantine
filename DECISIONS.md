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


## Ajout du 19 décembre à la décision 4 : essai du panneau

Aristide a essayé le panneau dans le simulateur.

- **Premier texte** (lignes jusqu'à 28 caractères, panneau de 2,65 x 0,47 m) : depuis le bout de la pièce, on ne lit que le début ou la fin de chaque ligne. Le panneau est plus large que le champ de vision (64 degrés), et la pièce ne fait que 1,60 m de profondeur : de face, il faudrait plus de 2,1 m de recul, alors que le mur d'en face est à 1,58 m au plus.
- **Correction :** des lignes de 14 caractères au plus (4 lignes, 53 caractères), soit un panneau de 1,28 x 0,62 m. La taille de lettre, elle, ne change pas (100,3 mm). La règle qu'on en retient : la largeur du texte doit rester sous le champ de vision à la plus grande distance de face, et le texte ne se règle plus à l'œil.
- **Résultat :** depuis le fond de la pièce (z = 0,80 et 0,78 m, à 1,58 m du panneau), Aristide lit les quatre lignes en entier : « Clics souris : droit : saisir, R : tourner, gauche : aller ».
- **Ce qui reste non essayé :** la lecture depuis la place la plus lointaine (2,86 m, de biais, depuis un coin) ; la lecture par la personne servie ; un casque réel (la densité de 9,9 pixels par degré est celle de la fenêtre du simulateur).

## Décision 6 : ombres coupées par défaut dans le simulateur (jalon 4, 22 décembre 2026)

**Contexte.** À deux yeux, une image dure environ 37 ms dans le simulateur (le second œil coûte presque autant que le premier, voir MESURES.md, jalon 4). Les ombres du soleil sont le poste que la coupure fait le plus baisser.

**Choix.** `NK_XR_SHADOW` vaut 0 par défaut dans le simulateur et 1 quand un casque réel est lié. `NK_XR_SHADOW=1` remet les ombres dans le simulateur.

**Raisons.** Gain mesuré : environ 8,9 ms de moins par image à deux yeux (36,8 à 27,9 ms en moyenne). Aucun pixel ne change sur deux vues (face au panneau et vue A). Le panneau reste lisible, même hauteur de lettre.

**Risques et à revoir.** Seules deux vues ont été comparées, sans meuble en main ni vue du sol près d'un meuble ; les ombres peuvent aider à placer un meuble au sol. À revérifier lors de l'essai par la personne servie. Non essayé dans un casque réel. Patrick doit relire cette décision et dire s'il veut les ombres pour l'essai final.

## Relecture de la décision 6 par Patrick (27 décembre 2026)

**Validée**, y compris pour l'essai final : les ombres restent coupées par défaut dans le simulateur.

- J'ai refait la mesure sur ma machine (MESURES.md, jalon 4, machine de Patrick) : couper les ombres fait passer l'image à deux yeux de 271,9 à 197,1 ms en moyenne (−28 %). Le gain est du même ordre que chez Martial (−24 %) sur une machine très différente : il ne vient pas d'une seule carte graphique.
- Martial n'a trouvé aucun pixel différent sur deux vues avec et sans ombres : ce qu'on perd à l'écran n'est pas encore visible, ce qu'on gagne en temps l'est.
- **Condition pour l'essai final :** avant l'essai par la personne servie, comparer une capture avec un meuble en main près du sol, avec et sans ombres. Si l'ombre se voit et aide à poser le meuble, on fait l'essai avec `NK_XR_SHADOW=1` sur la machine de Martial (la plus rapide), et on le note ici.

## Décision 7 : comment enregistrer l'arrangement des meubles (jalon 5, 28 décembre 2026)

**Le problème.** Au jalon 5, la pièce doit se garder et se recharger. Quand l'utilisateur a déplacé et tourné les meubles, le programme doit retrouver exactement cet arrangement au lancement suivant. Il faut choisir ce qu'on écrit, sous quelle forme, et que faire d'un fichier abîmé.

**Option A : recopier la scène telle quelle**, la structure `Scene` écrite d'un bloc dans un fichier binaire. C'est court à écrire. Mais le fichier dépend de la disposition de la structure en mémoire : si on ajoute un champ ou si le compilateur change, l'ancien fichier se relit de travers, sans message. Il embarque aussi les dimensions et la prise en main, qui n'ont rien à faire dans une sauvegarde, et on ne peut ni le lire ni le corriger à la main.

**Option B : un fichier texte versionné.** Première ligne `VERSION 1`, puis une ligne par meuble (`meuble nom x z quarts`), puis `FIN n`. Le nom du meuble sert d'identifiant : il ne change pas et n'est jamais réutilisé. On n'écrit que ce que l'utilisateur change (la position du centre et les quarts de tour) ; les dimensions et le fichier `.obj` restent dans `objets.txt`, une seule source pour chaque information. Les décimaux sont écrits avec 9 chiffres significatifs, ce qui rend le même float à la relecture ; avec 6 chiffres, le test montre que la valeur ne revient pas.

**Le choix : l'option B.** Pour un fichier abîmé, on a aussi hésité entre ignorer la ligne fautive et continuer, ou refuser tout le fichier. On refuse tout : un meuble resté à sa place de départ pendant que les autres sont à leur place sauvegardée peut se retrouver dans un autre, et la pièce chargée ne serait ni l'arrangement sauvegardé ni le départ. Au moindre défaut (version inconnue, ligne illisible ou coupée, meuble inconnu, en double ou absent, quart de tour hors de 0 à 3, meuble hors de la pièce, deux meubles qui se chevauchent, `FIN` absente ou fausse), la scène n'est pas touchée, le programme démarre sur `objets.txt`, et le journal dit la ligne et la raison.

**La raison.** Un fichier texte avec un numéro de version se relit des années plus tard, se vérifie à l'œil et se corrige à la main ; le compte de la ligne `FIN` détecte un fichier coupé ; et refuser en bloc garantit qu'on ne charge jamais une pièce à moitié sauvegardée. L'écriture passe par un fichier `.tmp` puis un remplacement : une sauvegarde interrompue ne détruit pas l'ancienne.

**Ce que cette décision ne règle pas.** Le dossier où le fichier est rangé et le moment de la sauvegarde sont fixés avec le branchement dans `main.cpp` (voir l'ajout à cette décision). Les circuits sont sauvegardés par Patrick dans `sauvegarde.h`, dans un fichier à part : les deux sauvegardes ne se touchent pas.

## Ajout du 28 décembre à la décision 7 : où va le fichier et quand on l'écrit

**Où.** Dans un dossier de données de l'utilisateur (`%LOCALAPPDATA%\VRCantine` sous Windows), ou dans le dossier donné par `VR20_SAUVEGARDE`. L'autre choix était de le mettre à côté de l'exécutable ou du dépôt. On l'écarte : une reconstruction du programme ou un `git clean` l'effacerait, et un `git add` pourrait le pousser par erreur.

**Quand.** À chaque meuble relâché, pas à chaque quart de tour ni à la fermeture : un meuble tenu en main n'est pas posé, et une fermeture brutale ne doit pas perdre l'arrangement. Le fichier est remplacé en entier à chaque fois (`.tmp` puis remplacement).

**Ce qui a été essayé.** Sur la machine de Martial, avec la souris : dix meubles posés, dix sauvegardes, les cinq positions du fichier égales à celles du journal ; relance : les cinq positions reviennent ; fichier coupé (sans `FIN`) : refusé avec sa ligne, départ de `objets.txt` ; fichier absent : départ de `objets.txt` ; un fichier fait à la main avec la table de restaurant tournée : le quart de tour revient. **Non essayé :** un quart de tour fait à la souris puis rechargé, le casque réel, une autre machine que celle de Martial.
