// Tests du déplacement d'un poste, du recalcul des croisements et de la
// sauvegarde des circuits (sauvegarde.h). Aucun kit nécessaire. Il lit
// circuits.txt et écrit un fichier d'essai dans ce dossier, donc il se lance
// depuis ce dossier :
//   clang++ -std=c++17 -Wall -Wextra test_sauvegarde.cpp -o test_sauvegarde && ./test_sauvegarde
// Les positions des déplacements sont des cas d'essai, pas des cotes de la
// cantine.
#include "sauvegarde.h"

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

static bool MemesPostes(const Circuit &a, const Circuit &b) {
	if (a.n != b.n)
		return false;
	for (int i = 0; i < a.n; ++i) {
		const PosteCuisine &p = a.postes[i], &q = b.postes[i];
		if (std::strcmp(p.nom, q.nom) != 0 || p.place != q.place || p.mesure != q.mesure)
			return false;
		if (p.place && !Egaux(p.p, q.p))
			return false;
	}
	return true;
}

static bool MemeAnnonce(const Annonce &a, const Annonce &b) {
	if (a.nLignes != b.nLignes)
		return false;
	for (int i = 0; i < a.nLignes; ++i)
		if (std::strcmp(a.lignes[i], b.lignes[i]) != 0)
			return false;
	return true;
}

static const char *Ligne(const Bilan &b, int i) {
	return i < b.annonce.nLignes ? b.annonce.lignes[i] : "";
}

static const PosteCuisine *Trouver(const Circuit &c, const char *nom) {
	for (int i = 0; i < c.n; ++i)
		if (std::strcmp(c.postes[i].nom, nom) == 0)
			return &c.postes[i];
	return nullptr;
}

// Écrit, relit et compare : les postes et l'annonce doivent être les mêmes.
static void AllerRetour(const Circuit &propre, const Circuit &sale) {
	static char texte[8192];
	const int n = EcrireCircuits(propre, sale, texte, (int)sizeof(texte));
	VERIFIE(n > 0 && n == (int)std::strlen(texte));
	Circuit p2, s2;
	char erreur[160] = "";
	const bool lu = LireCircuits(texte, p2, s2, erreur, (int)sizeof(erreur));
	VERIFIE(lu);
	if (!lu)
		std::printf("  relecture : %s\n", erreur);
	VERIFIE(MemesPostes(propre, p2));
	VERIFIE(MemesPostes(sale, s2));
	const Bilan avant = Recalculer(propre, sale), apres = Recalculer(p2, s2);
	VERIFIE(avant.nTrouves == apres.nTrouves);
	VERIFIE(MemeAnnonce(avant.annonce, apres.annonce));
}

int main() {
	char erreur[160] = "";
	Circuit propre, sale;
	const bool lu = ChargerCircuits("circuits.txt", propre, sale, erreur, (int)sizeof(erreur));
	VERIFIE(lu);
	if (!lu) {
		std::printf("circuits.txt : %s\n", erreur);
		return 1;
	}

	// 1. Les circuits du dépôt : un croisement, poste commun au comptoir.
	Bilan b = Recalculer(propre, sale);
	VERIFIE(b.nTrouves == 1);
	VERIFIE(b.premier.type == TypeCroisement::PosteCommun);
	VERIFIE(std::strcmp(Ligne(b, 0), "CROISEMENT 1/1") == 0);
	VERIFIE(std::strcmp(Ligne(b, 2), "A COMPTOIR") == 0);
	VERIFIE(std::strcmp(Ligne(b, 3), "POSITIONS ESTIMEES") == 0);
	AllerRetour(propre, sale);

	// 2. Un poste inconnu ne change rien.
	{
		Circuit p = propre, s = sale;
		VERIFIE(DeplacerPoste(p, s, "four", PointCm{ 0, 0 }, false, 0, 0) == 0);
		VERIFIE(MemesPostes(p, propre) && MemesPostes(s, sale));
	}

	// 3. Hors de la pièce (445 x 160 cm : demi-pièce 222 x 80) : refusé, rien
	//    ne bouge. Sur le bord : accepté.
	{
		Circuit p = propre, s = sale;
		VERIFIE(DeplacerPoste(p, s, "plonge", PointCm{ 223, 0 }, false, 222, 80) == -1);
		VERIFIE(DeplacerPoste(p, s, "plonge", PointCm{ 0, -81 }, false, 222, 80) == -1);
		VERIFIE(MemesPostes(p, propre) && MemesPostes(s, sale));
		VERIFIE(DeplacerPoste(p, s, "plonge", PointCm{ 222, -80 }, false, 222, 80) == 1);
		VERIFIE(Egaux(Trouver(s, "plonge")->p, PointCm{ 222, -80 }));
	}

	// 4. Le comptoir est dans les deux circuits : il bouge des deux côtés, et
	//    la sauvegarde reste relisible (LireCircuits refuse deux positions).
	{
		Circuit p = propre, s = sale;
		VERIFIE(DeplacerPoste(p, s, "comptoir", PointCm{ 120, -10 }, false, 222, 80) == 2);
		VERIFIE(Egaux(Trouver(p, "comptoir")->p, PointCm{ 120, -10 }));
		VERIFIE(Egaux(Trouver(s, "comptoir")->p, PointCm{ 120, -10 }));
		AllerRetour(p, s);
		b = Recalculer(p, s);
		VERIFIE(b.nTrouves == 1 && b.premier.type == TypeCroisement::PosteCommun);
	}

	// 5. La plonge passe de l'autre côté du circuit propre : le trajet de la
	//    vaisselle (comptoir 120,0 -> plonge 0,60) coupe réception ->
	//    réfrigérateur et réfrigérateur -> table. Trois croisements : deux
	//    francs et le poste commun. L'ordre de recherche (segment propre,
	//    puis segment sale) met en premier réception -> réfrigérateur.
	{
		Circuit p = propre, s = sale;
		VERIFIE(DeplacerPoste(p, s, "plonge", PointCm{ 0, 60 }, false, 222, 80) == 1);
		Croisement tous[8];
		const int n = TrouverCroisements(p, s, tous, 8);
		VERIFIE(n == 3);
		VERIFIE(tous[0].segPropre == 0 && tous[0].type == TypeCroisement::Franc);
		VERIFIE(tous[1].segPropre == 1 && tous[1].type == TypeCroisement::Franc);
		VERIFIE(tous[2].segPropre == 2 && tous[2].type == TypeCroisement::PosteCommun);
		b = Recalculer(p, s);
		VERIFIE(b.nTrouves == 3);
		VERIFIE(std::strcmp(Ligne(b, 0), "CROISEMENT 1/3") == 0);
		VERIFIE(std::strcmp(Ligne(b, 1), "CROISEMENT FRANC") == 0);
		AllerRetour(p, s);

		// Et elle revient : on retrouve le croisement de départ.
		VERIFIE(DeplacerPoste(p, s, "plonge", PointCm{ 215, -30 }, false, 222, 80) == 1);
		VERIFIE(MemeAnnonce(Recalculer(p, s).annonce, Recalculer(propre, sale).annonce));
	}

	// 6. Une position prise au ruban (mesure = oui) est gardée par la
	//    sauvegarde ; tant qu'un autre poste n'est pas mesuré, l'annonce dit
	//    toujours « positions estimées ».
	{
		Circuit p = propre, s = sale;
		VERIFIE(DeplacerPoste(p, s, "reception", PointCm{ -200, -60 }, true, 222, 80) == 1);
		VERIFIE(Trouver(p, "reception")->mesure);
		AllerRetour(p, s);
		VERIFIE(std::strcmp(Ligne(Recalculer(p, s), 3), "POSITIONS ESTIMEES") == 0);
		// Tous mesurés : la ligne disparaît.
		Circuit *cs[2] = { &p, &s };
		for (Circuit *c : cs)
			for (int i = 0; i < c->n; ++i)
				c->postes[i].mesure = true;
		VERIFIE(Recalculer(p, s).annonce.nLignes == 3);
		AllerRetour(p, s);
	}

	// 7. Un poste sans position (« ? ? ») passe la sauvegarde ; aucun calcul
	//    tant qu'il n'est pas placé, puis le placer relance le calcul.
	{
		const char *texte = "propre a ? ? non\npropre b 100 0 non\nsale c 50 -50 non\nsale d 50 50 non\n";
		Circuit p, s;
		VERIFIE(LireCircuits(texte, p, s, erreur, (int)sizeof(erreur)));
		VERIFIE(Recalculer(p, s).nTrouves == -1);
		AllerRetour(p, s);
		VERIFIE(DeplacerPoste(p, s, "a", PointCm{ 0, 0 }, false, 0, 0) == 1);
		b = Recalculer(p, s);
		VERIFIE(b.nTrouves == 1 && b.premier.type == TypeCroisement::Franc);
	}

	// 8. Texte trop petit : -1 et chaîne vide, jamais de texte coupé.
	{
		char petit[64];
		VERIFIE(EcrireCircuits(propre, sale, petit, (int)sizeof(petit)) == -1);
		VERIFIE(petit[0] == '\0');
		char minuscule[8];
		VERIFIE(EcrireCircuits(propre, sale, minuscule, (int)sizeof(minuscule)) == -1);
		VERIFIE(minuscule[0] == '\0');
		VERIFIE(EcrireCircuits(propre, sale, nullptr, 10) == -1);
	}

	// 9. Le fichier : sauvegarder, recharger, sauvegarder par-dessus.
	{
		const char *chemin = "essai_circuits_sauve.txt";
		std::remove(chemin);
		Circuit p = propre, s = sale;
		VERIFIE(DeplacerPoste(p, s, "plonge", PointCm{ 0, 60 }, false, 222, 80) == 1);
		VERIFIE(SauverCircuits(chemin, p, s, erreur, (int)sizeof(erreur)));
		Circuit p2, s2;
		VERIFIE(ChargerCircuits(chemin, p2, s2, erreur, (int)sizeof(erreur)));
		VERIFIE(MemesPostes(p, p2) && MemesPostes(s, s2));
		VERIFIE(Recalculer(p2, s2).nTrouves == 3);

		// Par-dessus l'ancien fichier (rename refuse une cible qui existe sous Windows).
		VERIFIE(SauverCircuits(chemin, propre, sale, erreur, (int)sizeof(erreur)));
		VERIFIE(ChargerCircuits(chemin, p2, s2, erreur, (int)sizeof(erreur)));
		VERIFIE(MemesPostes(propre, p2) && MemesPostes(sale, s2));
		VERIFIE(Recalculer(p2, s2).nTrouves == 1);

		// Ni .tmp ni .bak ne restent.
		std::FILE *f = std::fopen("essai_circuits_sauve.txt.tmp", "rb");
		VERIFIE(f == nullptr);
		if (f)
			std::fclose(f);
		f = std::fopen("essai_circuits_sauve.txt.bak", "rb");
		VERIFIE(f == nullptr);
		if (f)
			std::fclose(f);
		std::remove(chemin);

		// Un dossier qui n'existe pas : refus, avec une raison.
		erreur[0] = '\0';
		VERIFIE(!SauverCircuits("dossier_absent/x.txt", propre, sale, erreur, (int)sizeof(erreur)));
		VERIFIE(erreur[0] != '\0');
	}

	std::printf("%d verifications, %d echecs\n", essais, echecs);
	return echecs == 0 ? 0 : 1;
}
