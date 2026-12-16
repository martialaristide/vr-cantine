// Tests des circuits (circuits.h) : lecture du fichier, erreurs signalées avec
// leur ligne, recherche de tous les croisements. Aucun kit nécessaire.
// Il lit aussi circuits.txt, donc il se lance depuis ce dossier :
//   clang++ -std=c++17 -Wall -Wextra test_circuits.cpp -o test_circuits && ./test_circuits
// Les coordonnées des textes d'essai sont des cas d'essai, pas des cotes de la
// cantine.
#include "circuits.h"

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
static char erreur[160];

static bool Lire(const char *texte) {
	erreur[0] = '\0';
	return LireCircuits(texte, propre, sale, erreur, (int)sizeof(erreur));
}

// La lecture doit échouer, le message commencer par « ligne N : » et contenir
// le motif : un refus pour une autre raison ne compte pas.
static void RefuseALaLigne(const char *texte, int ligne, const char *motif, int ligneSource) {
	char attendu[32];
	std::snprintf(attendu, sizeof(attendu), "ligne %d :", ligne);
	++essais;
	if (Lire(texte) || std::strncmp(erreur, attendu, std::strlen(attendu)) != 0 || !std::strstr(erreur, motif)) {
		++echecs;
		std::printf("ECHEC ligne %d : texte accepte ou mauvaise ligne (\"%s\")\n", ligneSource, erreur);
	}
}

int main() {
	Croisement c[8];

	// --- Deux croisements francs. Propre : A -> B -> C (un L). Sale : D -> E -> F.
	// D -> E coupe A -> B en (100, 0) ; E -> F coupe B -> C en (200, 50).
	VERIFIE(Lire("# commentaire\n"
	             "\n"
	             "propre A 0 0 oui\n"
	             "propre B 200 0 oui\n"
	             "propre C 200 100 non\n"
	             "sale D 100 -50 oui\n"
	             "sale E 100 50 oui\n"
	             "sale F 300 50 oui\n"));
	VERIFIE(propre.n == 3 && sale.n == 3);
	VERIFIE(propre.postes[2].p.x == 200 && propre.postes[2].p.y == 100);
	VERIFIE(!propre.postes[2].mesure && propre.postes[0].mesure);
	VERIFIE(!ToutMesure(propre) && ToutMesure(sale)); // résultat provisoire : C non mesuré
	VERIFIE(TrouverCroisements(propre, sale, c, 8) == 2);
	VERIFIE(c[0].segPropre == 0 && c[0].segSale == 0 && c[0].type == TypeCroisement::Franc);
	VERIFIE(c[1].segPropre == 1 && c[1].segSale == 1 && c[1].type == TypeCroisement::Franc);
	char phrase[160];
	DecrireCroisement(propre, sale, c[0], phrase, (int)sizeof(phrase));
	VERIFIE(std::strcmp(phrase, "propre A -> B / sale D -> E : franc") == 0);

	// Plus de croisements que de place : le nombre total est rendu, la place
	// libre n'est pas dépassée.
	c[1].segPropre = -7;
	VERIFIE(TrouverCroisements(propre, sale, c, 1) == 2);
	VERIFIE(c[0].segPropre == 0 && c[1].segPropre == -7);

	// --- Les deux circuits passent par le même poste : un poste commun.
	VERIFIE(Lire("propre table -60 -45 non\n"
	             "propre comptoir 100 0 non\n"
	             "sale comptoir 100 0 non\n"
	             "sale plonge 180 60 non\n"));
	VERIFIE(TrouverCroisements(propre, sale, c, 8) == 1);
	VERIFIE(c[0].type == TypeCroisement::PosteCommun);
	DecrireCroisement(propre, sale, c[0], phrase, (int)sizeof(phrase));
	VERIFIE(std::strcmp(phrase, "propre table -> comptoir / sale comptoir -> plonge : poste commun") == 0);

	// --- Le même couloir : une superposition.
	VERIFIE(Lire("propre A 0 0 oui\npropre B 200 0 oui\nsale C 100 0 oui\nsale D 300 0 oui\n"));
	VERIFIE(TrouverCroisements(propre, sale, c, 8) == 1);
	VERIFIE(c[0].type == TypeCroisement::Superposition);

	// --- Deux circuits parallèles : aucun croisement.
	VERIFIE(Lire("propre A 0 0 oui\npropre B 200 0 oui\nsale C 0 30 oui\nsale D 200 30 oui\n"));
	VERIFIE(TrouverCroisements(propre, sale, c, 8) == 0);

	// --- Fin de ligne Windows (\r\n) acceptée.
	VERIFIE(Lire("propre A 0 0 oui\r\npropre B 1 0 oui\r\nsale C 0 5 oui\r\nsale D 1 5 oui\r\n"));

	// --- Une position inconnue : lecture acceptée, mais aucun calcul.
	VERIFIE(Lire("propre A ? ? non\npropre B 0 0 non\nsale C 5 5 non\nsale D 6 6 non\n"));
	VERIFIE(!propre.postes[0].place);
	VERIFIE(TrouverCroisements(propre, sale, c, 8) == -1);

	// --- Erreurs : refusées, avec le bon numéro de ligne.
	RefuseALaLigne("propre A 0 0 oui\nvaisselle B 1 1 oui\n", 2, "propre ou sale", __LINE__);
	RefuseALaLigne("propre A ? ? oui\n", 1, "ne peut pas", __LINE__); // « ? » déclaré mesuré
	RefuseALaLigne("propre A 12a 0 oui\n", 1, "entiers", __LINE__);
	RefuseALaLigne("propre A ? 0 non\n", 1, "tous deux", __LINE__); // x inconnu, y connu
	RefuseALaLigne("propre A 0 0\n", 1, "5 colonnes", __LINE__);
	RefuseALaLigne("propre A 0 0 oui en_trop\n", 1, "5 colonnes", __LINE__);
	RefuseALaLigne("propre A 0 0 peut-etre\n", 1, "oui ou non", __LINE__); // mot long : pas coupé
	RefuseALaLigne("propre un_nom_de_poste_de_plus_de_31_caracteres 0 0 oui\n", 1, "trop long", __LINE__);
	// M est dans les deux circuits, mais à deux endroits différents.
	RefuseALaLigne("propre A 0 0 oui\npropre M 50 50 oui\nsale M 60 50 oui\n", 3, "autre position", __LINE__);
	// M placé d'un côté, « ? » de l'autre.
	RefuseALaLigne("propre A 0 0 oui\npropre M 50 50 non\nsale M ? ? non\n", 3, "autre position", __LINE__);
	RefuseALaLigne("propre A 0 0 oui\npropre B 1 0 oui\nsale C 5 5 oui\n", 3, "deux postes", __LINE__);
	{
		static char long_texte[64 * 40];
		long_texte[0] = '\0';
		for (int i = 0; i < kMaxPostes + 1; ++i) {
			char l[40];
			std::snprintf(l, sizeof(l), "propre P%d %d 0 oui\n", i, i);
			std::strcat(long_texte, l);
		}
		RefuseALaLigne(long_texte, kMaxPostes + 1, "trop de postes", __LINE__); // un poste de trop
	}

	// --- Le fichier du dépôt se lit. Tant qu'une position vaut « ? », le
	// calcul est refusé (-1) ; une fois les positions saisies, il rend un nombre.
	const bool ok = ChargerCircuits("circuits.txt", propre, sale, erreur, (int)sizeof(erreur));
	VERIFIE(ok);
	if (ok) {
		const int n = TrouverCroisements(propre, sale, c, 8);
		const bool place = ToutPlace(propre) && ToutPlace(sale);
		VERIFIE(place ? n >= 0 : n == -1);
		std::printf("circuits.txt : %d postes propres, %d postes sales, %s\n", propre.n, sale.n,
		            place ? (ToutMesure(propre) && ToutMesure(sale) ? "positions mesurees"
		                                                            : "positions provisoires")
		                  : "positions non mesurees : aucun croisement calcule");
	} else {
		std::printf("circuits.txt : %s\n", erreur);
	}

	std::printf("%d verifications, %d echec(s)\n", essais, echecs);
	return echecs == 0 ? 0 : 1;
}
