// Tests du classement des croisements (croisements.h). Aucun kit nécessaire.
// Construire et lancer :
//   clang++ -std=c++17 -Wall -Wextra test_croisements.cpp -o test_croisements && ./test_croisements
//
// Chaque cas est vérifié dans ses 8 variantes : les deux segments dans un ordre
// puis dans l'autre, et chaque segment parcouru dans un sens puis dans l'autre.
// Le type de croisement ne doit dépendre d'aucun de ces choix.
// Les coordonnées sont des cas d'essai en centimètres, pas des cotes de la
// cantine.
#include "croisements.h"

#include <cstdio>

using vr20::PointCm;
using vr20::SegmentCm;
using vr20::TypeCroisement;

static int echecs = 0;
static int essais = 0;

static SegmentCm Seg(int ax, int ay, int bx, int by) {
	return SegmentCm{ PointCm{ ax, ay }, PointCm{ bx, by } };
}

static SegmentCm Inverse(SegmentCm s) {
	return SegmentCm{ s.b, s.a };
}

static void Cas(const char *nom, SegmentCm s, SegmentCm t, TypeCroisement attendu) {
	for (int v = 0; v < 8; ++v) {
		SegmentCm p = (v & 1) ? Inverse(s) : s;
		SegmentCm q = (v & 2) ? Inverse(t) : t;
		const TypeCroisement obtenu = (v & 4) ? vr20::ClasserSegments(q, p) : vr20::ClasserSegments(p, q);
		++essais;
		if (obtenu != attendu) {
			++echecs;
			std::printf("ECHEC %s (variante %d) : attendu %s, obtenu %s\n", nom, v, vr20::NomType(attendu),
			            vr20::NomType(obtenu));
		}
	}
}

int main() {
	using T = TypeCroisement;

	// --- Franc : les segments se traversent, en un point intérieur à chacun.
	Cas("X", Seg(0, 0, 100, 100), Seg(0, 100, 100, 0), T::Franc);
	Cas("plus", Seg(0, 50, 100, 50), Seg(50, 0, 50, 100), T::Franc);
	// Le point de croisement (1,5 ; 0,5) n'est pas entier : le calcul reste exact.
	Cas("croisement hors grille", Seg(0, 0, 3, 1), Seg(0, 1, 3, 0), T::Franc);
	// 500 m : un produit vectoriel vaut 2,5 milliards, plus qu'un int ne peut
	// contenir (environ 2,1 milliards). Calculé en int, il changerait de signe
	// et ce croisement deviendrait « aucun » : d'où le long long.
	Cas("grandes coordonnees", Seg(0, 0, 50000, 50000), Seg(0, 50000, 40000, 0), T::Franc);

	// --- Contact : une extrémité touche l'intérieur de l'autre segment.
	Cas("T", Seg(0, 0, 100, 0), Seg(50, 0, 50, 80), T::Contact);
	Cas("T en biais", Seg(0, 0, 100, 100), Seg(50, 50, 90, 10), T::Contact);

	// --- Superposition : même droite, tronçon commun de longueur non nulle.
	Cas("decales", Seg(0, 0, 100, 0), Seg(50, 0, 150, 0), T::Superposition);
	Cas("l'un dans l'autre", Seg(0, 0, 100, 0), Seg(20, 0, 80, 0), T::Superposition);
	Cas("identiques", Seg(0, 0, 100, 100), Seg(0, 0, 100, 100), T::Superposition);
	Cas("verticaux", Seg(10, 0, 10, 100), Seg(10, 50, 10, 200), T::Superposition);
	// Une extrémité partagée ET un tronçon commun : la superposition l'emporte.
	Cas("depart commun", Seg(0, 0, 100, 0), Seg(0, 0, 40, 0), T::Superposition);

	// --- Poste commun : une extrémité commune, sans tronçon commun.
	Cas("L", Seg(0, 0, 100, 0), Seg(100, 0, 100, 100), T::PosteCommun);
	Cas("bout a bout", Seg(0, 0, 100, 0), Seg(100, 0, 200, 0), T::PosteCommun);
	Cas("V", Seg(0, 0, 100, 50), Seg(0, 0, 100, -50), T::PosteCommun);

	// --- Aucun point commun.
	Cas("paralleles", Seg(0, 0, 100, 0), Seg(0, 10, 100, 10), T::Aucun);
	Cas("alignes a 1 cm", Seg(0, 0, 100, 0), Seg(101, 0, 200, 0), T::Aucun);
	Cas("1 cm au-dessus", Seg(0, 0, 100, 0), Seg(50, 1, 50, 100), T::Aucun);
	// Les droites se coupent en (50, 50), mais hors du premier segment.
	Cas("trop court", Seg(0, 0, 10, 10), Seg(0, 100, 100, 0), T::Aucun);

	// --- Segment réduit à un point (deux postes saisis au même endroit).
	Cas("point sur l'interieur", Seg(50, 0, 50, 0), Seg(0, 0, 100, 0), T::Contact);
	Cas("point sur une extremite", Seg(100, 0, 100, 0), Seg(0, 0, 100, 0), T::PosteCommun);
	Cas("point a l'ecart", Seg(50, 5, 50, 5), Seg(0, 0, 100, 0), T::Aucun);
	Cas("deux points confondus", Seg(7, 7, 7, 7), Seg(7, 7, 7, 7), T::PosteCommun);

	std::printf("%d verifications, %d echec(s)\n", essais, echecs);
	return echecs == 0 ? 0 : 1;
}
