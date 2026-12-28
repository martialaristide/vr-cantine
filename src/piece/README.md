# src/piece : la pièce à l'échelle et ses meubles

`main.cpp` est la démo NKXRDemo du kit Nkentseu (NKXR, Rihen Universe), modifiée pour ce projet. La boucle XR, la stéréo simulée (deux yeux, souris = tête) et les crochets de capture sont ceux de la démo. Ce qui change :

- la scène est une pièce vide rectangulaire (sol, quatre murs et plafond, plus un mètre virtuel de 1,00 m), en mètres, avec `y = 0` au sol ;
- les dimensions se règlent en centimètres avec `VR20_LONGUEUR_CM`, `VR20_LARGEUR_CM` et `VR20_HAUTEUR_CM` ;
- sans ces trois variables, le programme utilise 600 x 400 x 280 cm. **Ce sont des valeurs de substitution, pas des mesures de la cantine.** Le programme l'écrit dans la fenêtre et dans son journal ;
- **jalon 2 :** cinq meubles, lus dans `objets.txt` et chargés chacun depuis son fichier `.obj` (dossier `objets/`). On les saisit, on les déplace, on les tourne et on les pose (voir « Réaménager la pièce ») ;
- **jalon 2 :** le déplacement se fait par téléportation avec fondu au noir (voir `DECISIONS.md`, décision 3) ;
- le temps d'image est mesuré et écrit dans `temps_image.txt` à la fermeture ;
- la variable `VR20_API` choisit l'API graphique (voir plus bas).

## Construire et lancer

Ce programme se compile dans l'espace de travail Nkentseu. Il remplace le `main.cpp` de la démo, dont on garde une copie `main.cpp.orig`. Il utilise aussi `src/interaction/reamenagement.h`, qui se copie à côté du `main.cpp`.

```bash
S="$HOME/Nkentseu/Nkentseu/Applications/NKXRDemo/src/NKXRDemo"
cp -n "$S/main.cpp" "$S/main.cpp.orig"
cp src/piece/main.cpp src/interaction/reamenagement.h "$S/"
cd "$HOME/Nkentseu/Nkentseu"
JENGA_TRUST_ALL=1 jenga build --project NKXRDemo --config Release --platform Windows
export VR20_LONGUEUR_CM=445 VR20_LARGEUR_CM=160 VR20_HAUTEUR_CM=339
export VR20_DONNEES="$(cygpath -m "$HOME/vr-cantine/src/piece")"
VR20_API=dx11 NK_XR_SHOT=300 NK_XR_EXIT=900 jenga run NKXRDemo --config Release --platform Windows
```

`NK_XR_SHOT=300` enregistre les deux yeux en PNG à l'image 300, et `NK_XR_EXIT=900` ferme le programme à l'image 900. Les trois premières variables donnent la zone cuisine et plonge mesurée (4,45 m sur 1,60 m, hauteur 3,39 m) ; `VR20_DONNEES` désigne le dossier qui contient `objets.txt` et `objets/`.

## Réaménager la pièce

| Geste | Effet |
| --- | --- |
| clic droit maintenu sur un meuble | le saisir ; il suit le point du sol visé |
| relâcher | le poser (un message dit où) |
| R, meuble en main | un quart de tour ; contre un mur, le meuble est rentré juste ce qu'il faut pour tenir ; refusé s'il n'y a pas la place (autre meuble, ou plus grand que la pièce dans ce sens) |
| clic gauche sur le sol | se téléporter (fondu au noir de 0,12 s de chaque côté) |

Le rayon part de la main simulée, qui suit la tête : on vise avec la souris. Un meuble ne traverse ni un mur ni un autre meuble : s'il est bloqué dans un sens, il glisse dans l'autre. La téléportation est refusée dans un meuble, à moins de 20 cm d'un mur ou pendant qu'on tient un meuble. `VR20_DEPLACEMENT=continu` rend les flèches au déplacement continu de la démo.

**Les cotes des meubles.** `objets.txt` dit, pour chaque meuble, ses dimensions en centimètres et si elles sont mesurées (`oui`) ou de substitution (`non`). Au 12 décembre 2026, les cinq meubles sont aux cotes mesurées au ruban le 11 décembre : la table de restaurant (138 x 59 x 74 cm), la table de cuisine (247 x 60 x 90 cm), le congélateur coffre (130 x 80 x 76 cm), le réfrigérateur (48 x 48 x 141 cm) et l'étagère (138 x 60 x 90 cm). La table de restaurant appartient à la salle et non à la cuisine ; elle sert à essayer le réaménagement. Si un meuble reste à `non`, ses dimensions sont une valeur de substitution, **pas une mesure** : le programme l'écrit dans son journal et à l'écran. Pour remplacer une valeur : corriger la ligne dans `objets.txt`, passer `mesure` à `oui`, noter la cote dans `MESURES.md`, puis lancer `bash generer_obj.sh` pour refaire les fichiers `.obj`.

## Choix de l'API graphique (important)

Sur la machine de Martial (carte Intel HD Graphics 630), le choix automatique du moteur retient DirectX 12, qui refuse la compilation des shaders (`CreateShader fail 'PBR'`) : le programme s'arrête avec le code 6. La démo d'origine échoue de la même façon. Vulkan ne s'ouvre pas sur cette machine. Le programme accepte donc la variable `VR20_API` (`vulkan`, `dx12`, `dx11`, `opengl`). **DirectX 11 et OpenGL démarrent.**

Le bloc d'envoi des images à un vrai casque (`SubmitEyes`) est désactivé derrière `VR20_CASQUE`, car il ne se compile pas dans cette configuration et ne sert pas au simulateur.

## Régler l'écart entre les yeux

La variable `NK_XR_SIM_IPD` (en mètres) règle l'écart interpupillaire du simulateur. Exemple : `NK_XR_SIM_IPD=0.064` pour 64 mm. Sans elle, le simulateur utilise sa valeur par défaut. Les essais sont dans `docs/simulateur/` (20 mm et 120 mm).

## Réglages de mesure (jalon 4)

Variables d'environnement lues par `main.cpp`, toutes sans effet sur le comportement habituel quand elles ne sont pas définies :

- `VR20_NB_YEUX=1` : ne rend que l'œil gauche (2 par défaut). À utiliser avec `NK_XR_SPECTATOR=1`.
- `VR20_VSYNC=0` : coupe la vsync du périphérique graphique et de la fenêtre (1 par défaut).
- `VR20_ATTENTE_GPU=1` : attend le GPU avant `Present`, pour le découpage de l'image (0 par défaut). `WaitIdle` s'est montré sans effet à cet endroit.
- `VR20_PROFIL_VR=1` : applique dans le simulateur les réglages de rendu des yeux prévus pour le casque (0 par défaut). N'a pas accéléré l'image.
- `NK_XR_SHADOW` : ombres du soleil ; **0 par défaut dans le simulateur** depuis le jalon 4 (décision 6), 1 avec un casque lié.

Le journal écrit les lignes `Mesure`, `Temps d'image` et `Decoupage` ; `docs/simulateur/jalon4_stereo.txt` garde les sorties des 8 séries.

Le journal écrit aussi la ligne `Repartition des intervalles` : le nombre d'images par tranche de 1 ms (par exemple `33:563` : 563 images entre 33 et 34 ms). Elle montre si les images se regroupent sur une période d'écran (16,7 / 33,3 / 50 ms) ou si elles s'étalent.

## Le panneau annonce le premier croisement (jalon 4)

Au lancement, le programme lit les deux circuits dans `circuits.txt` : d'abord dans `VR20_DONNEES`, sinon dans `src/interaction/` (le dossier voisin dans le dépôt). Il cherche leurs croisements (`circuits.h`), les écrit tous dans le journal (`Croisement 1/1 : propre table_cuisine -> comptoir / sale comptoir -> plonge : poste commun`) et **remplace le texte du panneau par l'annonce du premier croisement** (`src/interaction/annonce.h`) :

```
CROISEMENT 1/1
POSTE COMMUN
A COMPTOIR
POSITIONS ESTIMEES
```

La dernière ligne reste tant qu'une position de `circuits.txt` n'est pas mesurée. Les consignes (clic droit, R, clic gauche) passent dans le texte d'aide en haut de la fenêtre, avec la phrase complète du premier croisement. `VR20_PANNEAU=consignes` remet le texte de `panneau.txt` sur le panneau. Capture : `docs/simulateur/jalon4_panneau_croisement_L.png` (tête figée face au panneau, à environ 1,56 m) ; le panneau fait 1,61 x 0,61 m, lettre de 99,4 mm.

Pour compiler dans l'espace Nkentseu, copier aussi `src/interaction/circuits.h`, `croisements.h`, `annonce.h` et `src/interface/panneau.h`, `son.h` à côté du `main.cpp`.

## Garder et recharger l'arrangement (jalon 5)

Quand on relâche un meuble (clic droit relâché), le programme enregistre la position et le quart de tour des cinq meubles dans `arrangement.txt`. Au lancement suivant, il les remet là où ils étaient. Les dimensions restent celles de `objets.txt`. Le format et le chargement tout ou rien sont décrits dans `src/interaction/README.md` et dans `DECISIONS.md` (décision 7).

- Dossier du fichier : `VR20_SAUVEGARDE` s'il est défini, sinon `%LOCALAPPDATA%\VRCantine` (hors du dépôt et hors de l'exécutable).
- `VR20_SAUVEGARDE=non` : pas de lecture ni d'écriture.
- Fichier absent : le programme part de `objets.txt`. Fichier refusé : il part de `objets.txt` aussi, et le journal dit la ligne et la raison. Pour revenir au rangement de départ, il suffit d'effacer `arrangement.txt`.
- Lignes du journal : `[VR20] Arrangement ...`.
