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
