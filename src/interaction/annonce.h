// =============================================================================
// VR-20, jalon 4 : le texte du panneau annonce le premier croisement trouvé.
//
// AnnoncerCroisement prend le résultat de TrouverCroisements (circuits.h) et
// écrit au plus quatre lignes courtes, en majuscules et sans accent, que le
// panneau (src/interface/panneau.h) sait dessiner :
//
//     CROISEMENT 1/1          le premier croisement et leur nombre
//     POSTE COMMUN            son type (décision 2)
//     A COMPTOIR              où il a lieu : « A » un poste ; « VERS » le poste
//                             le plus proche pour un croisement franc
//     POSITIONS ESTIMEES      si une position n'est pas mesurée (mesure = non)
//
// Sans croisement : « AUCUN CROISEMENT » ; s'il manque une position :
// « POSTES NON PLACES ». Chaque ligne tient en kAnnonceColonnes caractères
// (18) : 14 caractères donnent un panneau de 1,28 m (MESURES.md, jalon 3),
// 18 en donnent environ 1,65 m, moins que les 1,97 m que couvre le champ de
// 64 degrés à 1,58 m du mur. Un nom de poste trop long est coupé.
// Calcul pur : aucune dépendance au kit, ni à panneau.h.
// =============================================================================
#pragma once

#include "circuits.h"

#include <cstdio>
#include <cstring>

namespace vr20 {

constexpr int kAnnonceLignes = 4;
constexpr int kAnnonceColonnes = 18;

struct Annonce {
	char lignes[kAnnonceLignes][kAnnonceColonnes + 1];
	int nLignes;
};

// Ajoute une ligne : majuscules, « _ » devient une espace (la police du
// panneau n'a pas de « _ »), coupée à kAnnonceColonnes caractères.
inline void AjouterLigne(Annonce &a, const char *texte) {
	if (a.nLignes >= kAnnonceLignes)
		return;
	char *l = a.lignes[a.nLignes];
	int n = 0;
	for (const char *p = texte; *p != '\0' && n < kAnnonceColonnes; ++p) {
		char c = *p;
		if (c >= 'a' && c <= 'z')
			c = (char)(c - 'a' + 'A');
		else if (c == '_')
			c = ' ';
		l[n++] = c;
	}
	l[n] = '\0';
	++a.nLignes;
}

// Carré de la distance du point p au segment [a, b], en cm².
inline double Distance2PointSegment(PointCm p, PointCm a, PointCm b) {
	const double dx = b.x - a.x, dy = b.y - a.y;
	const double l2 = dx * dx + dy * dy;
	double t = 0.0;
	if (l2 > 0.0) {
		t = ((p.x - a.x) * dx + (p.y - a.y) * dy) / l2;
		t = t < 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
	}
	const double ex = a.x + t * dx - p.x, ey = a.y + t * dy - p.y;
	return ex * ex + ey * ey;
}

// Le poste qui situe le croisement : parmi les quatre extrémités des deux
// segments, celle qui est la plus proche de l'autre segment. Pour un poste
// commun, un contact ou une superposition, cette distance est nulle : c'est le
// poste où les deux circuits se touchent. Pour un croisement franc, c'est le
// poste le plus proche du point de croisement, à peu près (« vers »).
// À égalité, le premier trouvé : propre avant sale, départ avant arrivée.
inline const PosteCuisine &PosteDuCroisement(const Circuit &propre, const Circuit &sale, const Croisement &c) {
	const PosteCuisine *candidats[4] = { &propre.postes[c.segPropre], &propre.postes[c.segPropre + 1],
	                                     &sale.postes[c.segSale], &sale.postes[c.segSale + 1] };
	const PointCm s0 = propre.postes[c.segPropre].p, s1 = propre.postes[c.segPropre + 1].p;
	const PointCm t0 = sale.postes[c.segSale].p, t1 = sale.postes[c.segSale + 1].p;
	int meilleur = 0;
	double dMin = -1.0;
	for (int k = 0; k < 4; ++k) {
		const double d = (k < 2) ? Distance2PointSegment(candidats[k]->p, t0, t1)
		                         : Distance2PointSegment(candidats[k]->p, s0, s1);
		if (dMin < 0.0 || d < dMin) {
			dMin = d;
			meilleur = k;
		}
	}
	return *candidats[meilleur];
}

// nTrouves : le retour de TrouverCroisements (-1, 0 ou le nombre trouvé) ;
// premier : le premier croisement écrit par TrouverCroisements (lu seulement
// si nTrouves > 0).
inline Annonce AnnoncerCroisement(const Circuit &propre, const Circuit &sale, int nTrouves, const Croisement &premier) {
	Annonce a{};
	char ligne[64];
	if (nTrouves < 0) {
		AjouterLigne(a, "CROISEMENTS :");
		AjouterLigne(a, "POSTES NON PLACES");
		return a;
	}
	if (nTrouves == 0) {
		AjouterLigne(a, "AUCUN CROISEMENT");
	}
	else {
		std::snprintf(ligne, sizeof(ligne), "CROISEMENT 1/%d", nTrouves);
		AjouterLigne(a, ligne);
		AjouterLigne(a, premier.type == TypeCroisement::Franc ? "CROISEMENT FRANC" : NomType(premier.type));
		const PosteCuisine &lieu = PosteDuCroisement(propre, sale, premier);
		std::snprintf(ligne, sizeof(ligne), "%s %s", premier.type == TypeCroisement::Franc ? "VERS" : "A", lieu.nom);
		AjouterLigne(a, ligne);
	}
	if (!ToutMesure(propre) || !ToutMesure(sale))
		AjouterLigne(a, "POSITIONS ESTIMEES");
	return a;
}

} // namespace vr20
