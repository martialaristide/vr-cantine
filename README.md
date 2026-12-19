# VR-20 : la cuisine d'une cantine et la marche en avant

Projet de réalité virtuelle en C++ (cours ANI-4087). Une pièce réelle, une cuisine de cantine, est mesurée puis reconstruite à l'échelle dans le simulateur. On y trace le circuit des aliments et celui de la vaisselle sale, et on détecte leurs croisements.

## Organisation du dépôt

- `docs/PIECE.md` : la pièce réelle (observations, cotes, photos, personne servie)
- `src/piece/` : la pièce à l'échelle
- `src/interaction/` : tracé des circuits et détection des croisements
- `src/interface/` : affichage et retours à l'utilisateur
- `DECISIONS.md` : une décision par semaine (problème, deux options, choix, raison)
- `MESURES.md` : toutes les mesures, avec la façon dont elles ont été prises
- `CREDITS.md` : tout travail fait avec un outil est déclaré ici
- `RAPPORT.md` : rapport final
- `journal/` : un journal par membre

## Règle de l'équipe

Aucune mesure inventée. Ce qui n'est pas mesuré est écrit comme tel.

## Kit utilisé

R3D 1.1.0 (kit du cours, publié le 11 décembre 2026), avec Jenga 2.12.1 et le compilateur llvm-mingw de NKCode. Le kit n'est pas dans ce dépôt. La liaison à un vrai casque (OpenXR avec Vulkan) est coupée par défaut : elle utilise des appels absents de ce kit. Seul le simulateur est essayé.
