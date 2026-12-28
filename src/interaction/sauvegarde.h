// =============================================================================
// VR-20 : déplacer un poste, recalculer les croisements, sauvegarder les
// circuits et les recharger (jalon 5).
//
// - DeplacerPoste change la position d'un poste. Un poste partagé par les deux
//   circuits (le comptoir) bouge des deux côtés à la fois : LireCircuits refuse
//   un poste qui a deux positions, la sauvegarde doit donc rester relisible.
// - Recalculer refait la recherche des croisements et l'annonce du panneau
//   après un déplacement (TrouverCroisements, AnnoncerCroisement).
// - EcrireCircuits écrit les circuits dans le format de circuits.txt ;
//   LireCircuits relit exactement les mêmes postes (nom, position, « ? ? »,
//   mesure). SauverCircuits écrit d'abord un fichier .tmp, puis le met à la
//   place du fichier visé : une sauvegarde coupée en route ne casse pas
//   l'ancienne.
// Les commentaires de circuits.txt ne sont pas recopiés : on sauvegarde dans
// un autre fichier (circuits_sauve.txt), circuits.txt garde ses explications.
// Un poste déplacé dans le simulateur n'est pas une mesure : DeplacerPoste
// met mesure à non, sauf si l'appelant dit que la position vient du ruban.
// Calcul pur : aucune dépendance au kit.
// =============================================================================
#pragma once

#include "annonce.h"
#include "circuits.h"

#include <cstdio>
#include <cstring>

namespace vr20 {

// Rend le nombre de postes déplacés (2 pour un poste partagé), 0 si aucun poste
// ne porte ce nom, -1 si la position sort de la pièce (rien n'est changé).
// demiLongueurCm et demiLargeurCm : la moitié de la pièce le long de x et de y
// (la pièce est centrée sur l'origine) ; 0 ou moins : pas de contrôle.
inline int DeplacerPoste(Circuit &propre, Circuit &sale, const char *nom, PointCm p, bool mesure,
                         int demiLongueurCm, int demiLargeurCm) {
	if (demiLongueurCm > 0 && (p.x < -demiLongueurCm || p.x > demiLongueurCm))
		return -1;
	if (demiLargeurCm > 0 && (p.y < -demiLargeurCm || p.y > demiLargeurCm))
		return -1;
	int deplaces = 0;
	Circuit *circuits[2] = { &propre, &sale };
	for (Circuit *c : circuits)
		for (int i = 0; i < c->n; ++i)
			if (std::strcmp(c->postes[i].nom, nom) == 0) {
				c->postes[i].p = p;
				c->postes[i].place = true;
				c->postes[i].mesure = mesure;
				++deplaces;
			}
	return deplaces;
}

// Le résultat d'une recherche : le nombre de croisements (-1 : un poste sans
// position), le premier, et le texte du panneau qui va avec.
struct Bilan {
	int nTrouves;
	Croisement premier;
	Annonce annonce;
};

inline Bilan Recalculer(const Circuit &propre, const Circuit &sale) {
	Bilan b;
	std::memset(&b, 0, sizeof(b));
	b.nTrouves = TrouverCroisements(propre, sale, &b.premier, 1);
	b.annonce = AnnoncerCroisement(propre, sale, b.nTrouves, b.premier);
	return b;
}

// Écrit les deux circuits dans texte, au format de circuits.txt (propre puis
// sale, dans l'ordre du parcours). Rend le nombre de caractères écrits, ou -1
// si texte est trop petit (texte reste alors une chaîne vide).
inline int EcrireCircuits(const Circuit &propre, const Circuit &sale, char *texte, int taille) {
	if (!texte || taille <= 0)
		return -1;
	texte[0] = '\0';
	int ecrits = std::snprintf(texte, (size_t)taille,
	                           "# Circuits sauvegardés par le simulateur (format de circuits.txt).\n"
	                           "# circuit  poste  x_cm  y_cm  mesure\n");
	if (ecrits < 0 || ecrits >= taille) {
		texte[0] = '\0';
		return -1;
	}
	const Circuit *circuits[2] = { &propre, &sale };
	const char *noms[2] = { "propre", "sale" };
	for (int k = 0; k < 2; ++k)
		for (int i = 0; i < circuits[k]->n; ++i) {
			const PosteCuisine &q = circuits[k]->postes[i];
			char x[16], y[16];
			if (q.place) {
				std::snprintf(x, sizeof(x), "%d", q.p.x);
				std::snprintf(y, sizeof(y), "%d", q.p.y);
			} else {
				std::snprintf(x, sizeof(x), "?");
				std::snprintf(y, sizeof(y), "?");
			}
			const int n = std::snprintf(texte + ecrits, (size_t)(taille - ecrits), "%-7s %-15s %6s %6s  %s\n",
			                            noms[k], q.nom, x, y, q.mesure ? "oui" : "non");
			if (n < 0 || n >= taille - ecrits) {
				texte[0] = '\0';
				return -1;
			}
			ecrits += n;
		}
	return ecrits;
}

// Sauvegarde les circuits dans chemin. En cas d'erreur, rend false, écrit la
// raison dans erreur, et l'ancien fichier (s'il existe) n'est pas touché.
inline bool SauverCircuits(const char *chemin, const Circuit &propre, const Circuit &sale, char *erreur,
                           int tailleErreur) {
	static char texte[8192]; // 64 postes de moins de 80 caractères
	const int n = EcrireCircuits(propre, sale, texte, (int)sizeof(texte));
	if (n < 0) {
		Erreur(erreur, tailleErreur, 0, "circuits trop longs pour la sauvegarde");
		return false;
	}
	char tmp[512];
	if (std::snprintf(tmp, sizeof(tmp), "%s.tmp", chemin) >= (int)sizeof(tmp)) {
		Erreur(erreur, tailleErreur, 0, "chemin trop long");
		return false;
	}
	std::FILE *f = std::fopen(tmp, "wb");
	if (!f) {
		Erreur(erreur, tailleErreur, 0, "impossible d'écrire le fichier temporaire");
		return false;
	}
	const bool ecrit = std::fwrite(texte, 1, (size_t)n, f) == (size_t)n;
	const bool ferme = std::fclose(f) == 0;
	if (!ecrit || !ferme) {
		std::remove(tmp);
		Erreur(erreur, tailleErreur, 0, "écriture incomplète");
		return false;
	}
	// Sous Windows, rename échoue si la cible existe : l'ancien fichier passe
	// d'abord en .bak, et revient si le remplacement échoue.
	char bak[512];
	std::snprintf(bak, sizeof(bak), "%s.bak", chemin);
	std::remove(bak);
	const bool ancien = std::rename(chemin, bak) == 0;
	if (std::rename(tmp, chemin) != 0) {
		if (ancien)
			std::rename(bak, chemin);
		std::remove(tmp);
		Erreur(erreur, tailleErreur, 0, "impossible de remplacer le fichier");
		return false;
	}
	if (ancien)
		std::remove(bak);
	return true;
}

} // namespace vr20
