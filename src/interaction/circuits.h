// =============================================================================
// VR-20 : les deux circuits et tous leurs croisements (jalon 3).
//
// Un circuit est une suite de postes : le segment i va du poste i au poste i+1.
// Le circuit « propre » suit les aliments, le circuit « sale » la vaisselle.
// TrouverCroisements compare chaque segment propre à chaque segment sale avec
// ClasserSegments (croisements.h) et garde ceux qui ont un point commun.
//
// Les circuits se lisent dans un fichier texte (circuits.txt), une ligne par
// poste, dans l'ordre du parcours :
//     circuit  poste  x_cm  y_cm  mesure
// - circuit : propre ou sale ;
// - x_cm, y_cm : position du poste vue du dessus, en cm, par rapport au centre
//   de la pièce, x le long de la longueur, y le long de la largeur (le z de
//   objets.txt). « ? ? » : position non mesurée ;
// - mesure : oui si la position a été mesurée, non sinon (« ? » impose non).
// Un poste par lequel passent les deux circuits (le même nom) doit avoir la
// même position dans les deux. Les lignes vides et celles qui commencent par #
// sont ignorées.
// Calcul pur : aucune dépendance au kit.
// =============================================================================
#pragma once

#include "croisements.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace vr20 {

constexpr int kMaxPostes = 32;

// Un poste de la cuisine (nommé PosteCuisine depuis le jalon 4 : panneau.h a
// déjà un vr20::Poste, la place du visiteur devant le panneau).
struct PosteCuisine {
	char nom[32];
	PointCm p;
	bool place;  // faux : position « ? ? », non mesurée
	bool mesure; // vrai : position mesurée (voir MESURES.md)
};

struct Circuit {
	PosteCuisine postes[kMaxPostes];
	int n;
};

// Le segment segPropre (du poste segPropre au poste segPropre + 1 du circuit
// propre) et le segment segSale du circuit sale ont un point commun.
struct Croisement {
	int segPropre;
	int segSale;
	TypeCroisement type;
};

inline void Erreur(char *erreur, int taille, int ligne, const char *message) {
	if (erreur && taille > 0)
		std::snprintf(erreur, (size_t)taille, "ligne %d : %s", ligne, message);
}

// Lit un entier signé qui occupe tout le mot (« 12a » est refusé).
inline bool LireEntier(const char *mot, int &valeur) {
	char *fin = nullptr;
	const long v = std::strtol(mot, &fin, 10);
	if (fin == mot || *fin != '\0' || v < -1000000 || v > 1000000)
		return false;
	valeur = (int)v;
	return true;
}

// Lit le contenu d'un fichier de circuits. En cas d'erreur, rend false et
// écrit dans erreur la ligne fautive et la raison.
inline bool LireCircuits(const char *texte, Circuit &propre, Circuit &sale, char *erreur, int tailleErreur) {
	propre.n = 0;
	sale.n = 0;
	int ligne = 0;
	const char *debut = texte;
	while (*debut) {
		++ligne;
		const char *fin = std::strchr(debut, '\n');
		const size_t longueur = fin ? (size_t)(fin - debut) : std::strlen(debut);
		char l[256];
		if (longueur >= sizeof(l)) {
			Erreur(erreur, tailleErreur, ligne, "ligne trop longue");
			return false;
		}
		std::memcpy(l, debut, longueur);
		l[longueur] = '\0';
		debut = fin ? fin + 1 : debut + longueur;

		// Chaque mot tient dans 256 caractères, comme la ligne entière : sscanf ne
		// coupe donc jamais un mot en deux.
		char circuit[256], nom[256], xs[256], ys[256], mesure[256], reste[256];
		const int lus = std::sscanf(l, "%255s %255s %255s %255s %255s %255s", circuit, nom, xs, ys, mesure, reste);
		if (lus <= 0 || circuit[0] == '#')
			continue; // ligne vide ou commentaire
		if (lus != 5) {
			Erreur(erreur, tailleErreur, ligne, "il faut 5 colonnes : circuit poste x_cm y_cm mesure");
			return false;
		}
		if (std::strlen(nom) >= sizeof(PosteCuisine::nom)) {
			Erreur(erreur, tailleErreur, ligne, "nom de poste trop long (31 caractères au plus)");
			return false;
		}
		Circuit *c = nullptr;
		if (std::strcmp(circuit, "propre") == 0)
			c = &propre;
		else if (std::strcmp(circuit, "sale") == 0)
			c = &sale;
		else {
			Erreur(erreur, tailleErreur, ligne, "le circuit doit être propre ou sale");
			return false;
		}
		if (c->n >= kMaxPostes) {
			Erreur(erreur, tailleErreur, ligne, "trop de postes dans ce circuit");
			return false;
		}
		PosteCuisine p;
		std::memset(&p, 0, sizeof(p));
		std::snprintf(p.nom, sizeof(p.nom), "%s", nom);
		if (std::strcmp(mesure, "oui") == 0)
			p.mesure = true;
		else if (std::strcmp(mesure, "non") != 0) {
			Erreur(erreur, tailleErreur, ligne, "la colonne mesure doit valoir oui ou non");
			return false;
		}
		const bool xInconnu = std::strcmp(xs, "?") == 0;
		const bool yInconnu = std::strcmp(ys, "?") == 0;
		if (xInconnu != yInconnu) {
			Erreur(erreur, tailleErreur, ligne, "x et y doivent être tous deux connus ou tous deux « ? »");
			return false;
		}
		if (xInconnu) {
			if (p.mesure) {
				Erreur(erreur, tailleErreur, ligne, "une position « ? » ne peut pas être mesurée");
				return false;
			}
		} else {
			if (!LireEntier(xs, p.p.x) || !LireEntier(ys, p.p.y)) {
				Erreur(erreur, tailleErreur, ligne, "x et y doivent être des entiers en cm");
				return false;
			}
			p.place = true;
		}
		// Un poste partagé par les deux circuits : même position des deux côtés.
		const Circuit &autre = (c == &propre) ? sale : propre;
		for (int i = 0; i < autre.n; ++i) {
			const PosteCuisine &q = autre.postes[i];
			if (std::strcmp(q.nom, p.nom) == 0 &&
			    (q.place != p.place || (p.place && !Egaux(q.p, p.p)))) {
				Erreur(erreur, tailleErreur, ligne, "ce poste a une autre position dans l'autre circuit");
				return false;
			}
		}
		c->postes[c->n++] = p;
	}
	if (propre.n < 2 || sale.n < 2) {
		Erreur(erreur, tailleErreur, ligne, "chaque circuit doit avoir au moins deux postes");
		return false;
	}
	return true;
}

// Lit un fichier de circuits (64 Ko au plus).
inline bool ChargerCircuits(const char *chemin, Circuit &propre, Circuit &sale, char *erreur, int tailleErreur) {
	std::FILE *f = std::fopen(chemin, "rb");
	if (!f) {
		Erreur(erreur, tailleErreur, 0, "fichier introuvable");
		return false;
	}
	static char texte[65536];
	const size_t lus = std::fread(texte, 1, sizeof(texte) - 1, f);
	const bool tropGros = !std::feof(f);
	std::fclose(f);
	if (tropGros) {
		Erreur(erreur, tailleErreur, 0, "fichier trop gros");
		return false;
	}
	texte[lus] = '\0';
	for (size_t i = 0; i < lus; ++i)
		if (texte[i] == '\r')
			texte[i] = ' '; // fichier écrit sous Windows
	return LireCircuits(texte, propre, sale, erreur, tailleErreur);
}

inline bool ToutPlace(const Circuit &c) {
	for (int i = 0; i < c.n; ++i)
		if (!c.postes[i].place)
			return false;
	return true;
}

inline bool ToutMesure(const Circuit &c) {
	for (int i = 0; i < c.n; ++i)
		if (!c.postes[i].mesure)
			return false;
	return true;
}

// Cherche tous les croisements. Rend leur nombre (et en écrit au plus max dans
// sortie), ou -1 si un poste n'a pas de position : sans position, pas de
// calcul. Si une position n'est pas mesurée (mesure = non), le résultat est
// provisoire : à l'appelant de le dire (ToutMesure).
inline int TrouverCroisements(const Circuit &propre, const Circuit &sale, Croisement *sortie, int max) {
	if (!ToutPlace(propre) || !ToutPlace(sale))
		return -1;
	int trouves = 0;
	for (int i = 0; i + 1 < propre.n; ++i) {
		const SegmentCm s{ propre.postes[i].p, propre.postes[i + 1].p };
		for (int j = 0; j + 1 < sale.n; ++j) {
			const SegmentCm t{ sale.postes[j].p, sale.postes[j + 1].p };
			const TypeCroisement type = ClasserSegments(s, t);
			if (type == TypeCroisement::Aucun)
				continue;
			if (trouves < max)
				sortie[trouves] = Croisement{ i, j, type };
			++trouves;
		}
	}
	return trouves;
}

// Une phrase pour l'écran et le journal, par exemple :
// « propre table_cuisine -> comptoir / sale comptoir -> plonge : poste commun ».
inline void DecrireCroisement(const Circuit &propre, const Circuit &sale, const Croisement &c, char *texte,
                              int taille) {
	std::snprintf(texte, (size_t)taille, "propre %s -> %s / sale %s -> %s : %s", propre.postes[c.segPropre].nom,
	              propre.postes[c.segPropre + 1].nom, sale.postes[c.segSale].nom, sale.postes[c.segSale + 1].nom,
	              NomType(c.type));
}

} // namespace vr20
