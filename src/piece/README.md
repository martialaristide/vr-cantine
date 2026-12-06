# src/piece : la pièce vide à l'échelle

`main.cpp` est la démo NKXRDemo du kit Nkentseu (NKXR, Rihen Universe), modifiée pour ce projet. La boucle XR, la stéréo simulée (deux yeux, souris = tête) et les crochets de capture sont ceux de la démo. Ce qui change :

- la scène est une pièce vide rectangulaire (sol, quatre murs et plafond, plus un mètre virtuel de 1,00 m), en mètres, avec `y = 0` au sol ;
- les dimensions se règlent en centimètres avec `VR20_LONGUEUR_CM`, `VR20_LARGEUR_CM` et `VR20_HAUTEUR_CM` ;
- sans ces trois variables, le programme utilise 600 x 400 x 280 cm. **Ce sont des valeurs de substitution, pas des mesures de la cantine.** Le programme l'écrit dans la fenêtre et dans son journal ;
- le temps d'image est mesuré et écrit dans `temps_image.txt` à la fermeture ;
- la variable `VR20_API` choisit l'API graphique (voir plus bas).

## Construire et lancer

Ce programme se compile dans l'espace de travail Nkentseu. Il remplace le `main.cpp` de la démo, dont on garde une copie `main.cpp.orig`.

```bash
S="$HOME/Nkentseu/Nkentseu/Applications/NKXRDemo/src/NKXRDemo"
cp -n "$S/main.cpp" "$S/main.cpp.orig"
cp src/piece/main.cpp "$S/main.cpp"
cd "$HOME/Nkentseu/Nkentseu"
JENGA_TRUST_ALL=1 jenga build --project NKXRDemo --config Release --platform Windows
VR20_API=dx11 NK_XR_SHOT=300 NK_XR_EXIT=900 jenga run NKXRDemo --config Release --platform Windows
```

`NK_XR_SHOT=300` enregistre les deux yeux en PNG à l'image 300, et `NK_XR_EXIT=900` ferme le programme à l'image 900.

## Choix de l'API graphique (important)

Sur la machine de Martial (carte Intel HD Graphics 630), le choix automatique du moteur retient DirectX 12, qui refuse la compilation des shaders (`CreateShader fail 'PBR'`) : le programme s'arrête avec le code 6. La démo d'origine échoue de la même façon. Vulkan ne s'ouvre pas sur cette machine. Le programme accepte donc la variable `VR20_API` (`vulkan`, `dx12`, `dx11`, `opengl`). **DirectX 11 et OpenGL démarrent.**

Le bloc d'envoi des images à un vrai casque (`SubmitEyes`) est désactivé derrière `VR20_CASQUE`, car il ne se compile pas dans cette configuration et ne sert pas au simulateur.

## Régler l'écart entre les yeux

La variable `NK_XR_SIM_IPD` (en mètres) règle l'écart interpupillaire du simulateur. Exemple : `NK_XR_SIM_IPD=0.064` pour 64 mm. Sans elle, le simulateur utilise sa valeur par défaut. Les essais sont dans `docs/simulateur/` (20 mm et 120 mm).
