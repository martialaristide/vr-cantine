// Tests de l'annonce du premier croisement sur le panneau (annonce.h).
// Aucun kit nécessaire. Il lit aussi circuits.txt, donc il se lance depuis ce
// dossier :
//   clang++ -std=c++17 -Wall -Wextra test_annonce.cpp -o test_annonce && ./test_annonce
// Les coordonnées des textes d'essai sont des cas d'essai, pas des cotes de la
// cantine.
#include "annonce.h"
#include "../interface/panneau.h" // pour vérifier que le panneau sait dessiner chaque caractère

#include <cstdio>
#include <cstring>

using namespace vr20;

static int echecs = 0;
static int essais = 0;

#define VERIFIE(cond)                                                                      \
	do {                                                                                   \
		++essais;                                                                          \
		if (!(cond)) {                                                                     \
			++echecs;                                                                      \
			std::printf("ECHEC ligne %d : %s\n", __LINE__, #cond);                         \
		}                                                                                  \
	} while (0)

static Circuit propre, sale;
static Croisement c[8];
static int nTrouves = 0;

static Annonce Annoncer(const char *texte) {
	char erreur[160];
	const bool lu = LireCircuits(texte, propre, sale, erreur, (int)sizeof(erreur));
	VERIFIE(lu);
	nTrouves = TrouverCroisements(propre, sale, c, 8);
	return AnnoncerCroisement(propre, sale, nTrouves, c[0]);
}

// Toute annonce doit tenir sur le panneau : 4 lignes au plus, 18 caractères par
// ligne, 100 en tout, et aucun caractère que la police changerait en « ? ».
static void VerifieDessinable(const Annonce &a, int ligneSource) {
	int total = 0;
	bool ok = a.nLignes >= 1 && a.nLignes <= kLignesMax;
	for (int i = 0; i < a.nLignes; ++i) {
		const int n = (int)std::strlen(a.lignes[i]);
		total += n;
		ok = ok && n >= 1 && n <= kAnnonceColonnes;
		for (int k = 0; k < n; ++k)
			ok = ok && (a.lignes[i][k] == '?' || Glyphe(a.lignes[i][k]) != Glyphe('?'));
	}
	ok = ok && total <= kCaracteresMax;
	++essais;
	if (!ok) {
		++echecs;
		std::printf("ECHEC ligne %d : annonce que le panneau ne sait pas dessiner\n", ligneSource);
	}
}

static bool Ligne(const Annonce &a, int i, const char *attendu) {
	return i < a.nLignes && std::strcmp(a.lignes[i], attendu) == 0;
}

int main() {
	// --- Poste commun, positions mesurées : trois lignes, sans « estimées ».
	Annonce a = Annoncer("propre A 0 0 oui\n"
	                     "propre comptoir 100 0 oui\n"
	                     "sale comptoir 100 0 oui\n"
	                     "sale plonge 200 50 oui\n");
	VERIFIE(nTrouves == 1);
	VERIFIE(a.nLignes == 3);
	VERIFIE(Ligne(a, 0, "CROISEMENT 1/1"));
	VERIFIE(Ligne(a, 1, "POSTE COMMUN"));
	VERIFIE(Ligne(a, 2, "A COMPTOIR"));
	VerifieDessinable(a, __LINE__);

	// --- Le même, une position non mesurée : quatrième ligne.
	a = Annoncer("propre A 0 0 non\n"
	             "propre comptoir 100 0 oui\n"
	             "sale comptoir 100 0 oui\n"
	             "sale plonge 200 50 oui\n");
	VERIFIE(a.nLignes == 4);
	VERIFIE(Ligne(a, 3, "POSITIONS ESTIMEES"));
	VerifieDessinable(a, __LINE__);

	// --- Croisement franc : « vers » le poste le plus proche du point de croisement.
	// Propre A(0,0) -> B(200,0) ; sale D(30,-50) -> E(30,50) coupe en (30,0) : D et E sont
	// à 50 cm de [A,B], A est à 30 cm de [D,E], B à 170 cm. Le plus proche est A.
	a = Annoncer("propre A 0 0 oui\n"
	             "propre B 200 0 oui\n"
	             "sale D 30 -50 oui\n"
	             "sale E 30 50 oui\n");
	VERIFIE(nTrouves == 1);
	VERIFIE(Ligne(a, 1, "CROISEMENT FRANC"));
	VERIFIE(Ligne(a, 2, "VERS A"));
	VerifieDessinable(a, __LINE__);

	// --- Contact : l'extrémité sale E(100,0) touche le milieu de [A,B]. Le lieu est E.
	a = Annoncer("propre A 0 0 oui\n"
	             "propre B 200 0 oui\n"
	             "sale D 100 -80 oui\n"
	             "sale E 100 0 oui\n");
	VERIFIE(nTrouves == 1 && c[0].type == TypeCroisement::Contact);
	VERIFIE(Ligne(a, 1, "CONTACT"));
	VERIFIE(Ligne(a, 2, "A E"));

	// --- Superposition : un tronçon commun. Le lieu est une extrémité dans l'autre segment.
	a = Annoncer("propre A 0 0 oui\n"
	             "propre B 200 0 oui\n"
	             "sale D 100 0 oui\n"
	             "sale E 300 0 oui\n");
	VERIFIE(nTrouves == 1 && c[0].type == TypeCroisement::Superposition);
	VERIFIE(Ligne(a, 1, "SUPERPOSITION"));
	VERIFIE(Ligne(a, 2, "A B") || Ligne(a, 2, "A D"));

	// --- Deux croisements : on annonce le premier trouvé (premier segment propre) et le total.
	a = Annoncer("propre A 0 0 oui\n"
	             "propre B 200 0 oui\n"
	             "propre C 200 100 oui\n"
	             "sale D 100 -50 oui\n"
	             "sale E 100 50 oui\n"
	             "sale F 300 50 oui\n");
	VERIFIE(nTrouves == 2);
	VERIFIE(Ligne(a, 0, "CROISEMENT 1/2"));
	VERIFIE(Ligne(a, 1, "CROISEMENT FRANC"));

	// --- Aucun croisement : une ligne, plus « estimées » si besoin.
	a = Annoncer("propre A 0 0 oui\n"
	             "propre B 100 0 oui\n"
	             "sale D 0 100 non\n"
	             "sale E 100 100 oui\n");
	VERIFIE(nTrouves == 0);
	VERIFIE(a.nLignes == 2 && Ligne(a, 0, "AUCUN CROISEMENT") && Ligne(a, 1, "POSITIONS ESTIMEES"));
	VerifieDessinable(a, __LINE__);

	// --- Position manquante : pas de calcul, le panneau le dit.
	a = Annoncer("propre A 0 0 oui\n"
	             "propre B ? ? non\n"
	             "sale D 0 100 oui\n"
	             "sale E 100 100 oui\n");
	VERIFIE(nTrouves == -1);
	VERIFIE(a.nLignes == 2 && Ligne(a, 1, "POSTES NON PLACES"));
	VerifieDessinable(a, __LINE__);

	// --- Nom long avec « _ » : l'espace remplace « _ », la ligne est coupée à 18 caractères.
	a = Annoncer("propre zone_de_reception_des_denrees 0 0 oui\n"
	             "propre B 100 0 oui\n"
	             "sale zone_de_reception_des_denrees 0 0 oui\n"
	             "sale E 0 100 oui\n");
	VERIFIE(nTrouves == 1);
	VERIFIE(Ligne(a, 2, "A ZONE DE RECEPTIO"));
	VerifieDessinable(a, __LINE__);

	// --- Le vrai fichier circuits.txt (positions de substitution du 19 décembre).
	{
		char erreur[160];
		VERIFIE(ChargerCircuits("circuits.txt", propre, sale, erreur, (int)sizeof(erreur)));
		nTrouves = TrouverCroisements(propre, sale, c, 8);
		a = AnnoncerCroisement(propre, sale, nTrouves, c[0]);
		VERIFIE(nTrouves == 1);
		VERIFIE(Ligne(a, 0, "CROISEMENT 1/1"));
		VERIFIE(Ligne(a, 1, "POSTE COMMUN"));
		VERIFIE(Ligne(a, 2, "A COMPTOIR"));
		VERIFIE(Ligne(a, 3, "POSITIONS ESTIMEES"));
		VerifieDessinable(a, __LINE__);
		for (int i = 0; i < a.nLignes; ++i)
			std::printf("  panneau | %s\n", a.lignes[i]);
	}

	std::printf("%d verifications, %d echec(s)\n", essais, echecs);
	return echecs == 0 ? 0 : 1;
}
