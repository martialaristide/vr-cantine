// Tests du calcul de réaménagement (reamenagement.h). Aucun kit nécessaire.
// Construire et lancer :  clang++ -std=c++17 -Wall test_reamenagement.cpp -o test_reamenagement && ./test_reamenagement
#include "reamenagement.h"

#include <cstdio>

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

static bool Proche(float a, float b) {
	return std::fabs(a - b) < 1e-3f;
}

static vr20::Meuble Boite(const char *nom, float l, float p, float h, float x, float z, int q) {
	vr20::Meuble m;
	std::memset(&m, 0, sizeof(m));
	std::snprintf(m.nom, sizeof(m.nom), "%s", nom);
	m.l = l;
	m.p = p;
	m.h = h;
	m.x = x;
	m.z = z;
	m.quarts = q;
	m.mesure = true;
	return m;
}

int main() {
	using namespace vr20;
	const Piece piece = { 4.45f, 1.60f, 3.39f };

	// 1) Lecture du fichier des objets : la disposition de départ doit être valide.
	{
		Scene s;
		Vider(s, piece);
		const int n = ChargerObjets("../piece/objets.txt", s);
		VERIFIE(n == 5);
		VERIFIE(Proche(s.m[0].l, 1.38f) && Proche(s.m[0].p, 0.59f) && Proche(s.m[0].h, 0.74f));
		VERIFIE(s.m[0].mesure && s.m[1].mesure && s.m[3].mesure && s.m[4].mesure && !s.m[2].mesure);
		for (int i = 0; i < s.n; ++i) {
			VERIFIE(Libre(s, i, s.m[i].x, s.m[i].z, s.m[i].quarts));
		}
	}

	// 2) Poser : dans la pièce, sans chevaucher, bord contre bord autorisé.
	{
		Scene s;
		Vider(s, piece);
		s.m[0] = Boite("a", 1.0f, 0.5f, 0.8f, 0.f, 0.f, 0);
		s.m[1] = Boite("b", 1.0f, 0.5f, 0.8f, 2.f, 0.f, 0);
		s.n = 2;
		VERIFIE(Libre(s, 0, 0.f, 0.f, 0));
		VERIFIE(!Libre(s, 0, 1.5f, 0.f, 0));  // chevauche b (x de 1,5 +- 0,5 contre 2 +- 0,5)
		VERIFIE(Libre(s, 0, 1.0f, 0.f, 0));   // bord contre bord : x de 0,5 a 1,5 contre b de 1,5 a 2,5
		VERIFIE(!Libre(s, 0, -2.0f, 0.f, 0)); // sort par le mur de gauche (-2,225)
		VERIFIE(Libre(s, 0, -1.7f, 0.f, 0));
		VERIFIE(!Libre(s, 0, 0.f, 0.6f, 0));  // sort par le mur du fond (largeur 1,60 : limite 0,80, 0,6 + 0,25 = 0,85)
		VERIFIE(Libre(s, 0, 0.f, 0.5f, 0));
	}

	// 3) Rotation : echange l'emprise, rentre le meuble s'il est contre un mur,
	//    refuse faute de place, et distingue « rien en main ».
	{
		Scene s;
		Vider(s, piece);
		s.m[0] = Boite("table", 2.0f, 0.5f, 0.8f, 0.f, 0.f, 0);
		s.n = 1;
		Saisir(s, 0, 0.f, 0.f);
		VERIFIE(Tourner(s) == Rotation::PasLaPlace); // 2,0 m en travers d'une piece large de 1,60 m
		VERIFIE(s.m[0].quarts == 0);
		s.m[0].l = 1.0f;
		VERIFIE(Tourner(s) == Rotation::Faite);
		VERIFIE(s.m[0].quarts == 1 && Proche(DemiX(s.m[0]), 0.25f) && Proche(DemiZ(s.m[0]), 0.5f));
		for (int k = 0; k < 3; ++k) {
			Tourner(s);
		}
		VERIFIE(s.m[0].quarts == 0);
		Poser(s);
		VERIFIE(Tourner(s) == Rotation::RienEnMain);
	}
	{
		// contre le mur du fond (la piece va jusqu'a z = 0,80) : il est rentre pour tourner
		Scene s;
		Vider(s, piece);
		s.m[0] = Boite("etagere", 0.6f, 0.35f, 1.2f, 1.2f, 0.61f, 0);
		s.n = 1;
		Saisir(s, 0, 1.2f, 0.61f);
		VERIFIE(Tourner(s) == Rotation::Faite);
		VERIFIE(s.m[0].quarts == 1 && Proche(s.m[0].z, 0.5f) && Proche(s.m[0].x, 1.2f));
		VERIFIE(Libre(s, 0, s.m[0].x, s.m[0].z, s.m[0].quarts));
		// l'ecart de saisie a suivi : viser le meme point du sol ne ramene pas le meuble au mur
		Deplacer(s, 1.2f, 0.61f);
		VERIFIE(Proche(s.m[0].z, 0.5f));
	}
	{
		// un voisin empeche de tourner : refus, rien ne change
		Scene s;
		Vider(s, piece);
		s.m[0] = Boite("etagere", 0.6f, 0.35f, 1.2f, 1.2f, 0.61f, 0);
		s.m[1] = Boite("voisin", 0.6f, 0.4f, 1.0f, 1.2f, 0.1f, 0); // z de -0,1 a 0,3
		s.n = 2;
		Saisir(s, 0, 1.2f, 0.61f);
		VERIFIE(Tourner(s) == Rotation::PasLaPlace);
		VERIFIE(s.m[0].quarts == 0 && Proche(s.m[0].z, 0.61f));
	}

	// 4) Viser : le plus proche, et pas ce qui est derriere ou trop loin.
	{
		Scene s;
		Vider(s, piece);
		s.m[0] = Boite("proche", 1.f, 1.f, 1.f, 0.f, 0.f, 0);
		s.m[1] = Boite("loin", 1.f, 1.f, 1.f, 0.f, -2.f, 0);
		s.n = 2;
		const Vec3 o = { 0.f, 0.5f, 1.5f };
		const Vec3 vers = { 0.f, 0.f, -1.f };
		VERIFIE(Viser(s, o, vers, 10.f) == 0);
		VERIFIE(Viser(s, o, { 0.f, 0.f, 1.f }, 10.f) == -1); // on tourne le dos
		VERIFIE(Viser(s, o, vers, 0.5f) == -1);              // trop loin
		VERIFIE(Viser(s, { 0.f, 2.f, 1.5f }, vers, 10.f) == -1); // le rayon passe au-dessus (hauteur 1 m)
	}

	// 5) Sol vise.
	{
		float x = 0.f, z = 0.f;
		VERIFIE(SolVise({ 0.f, 1.5f, 0.f }, { 0.f, -1.f, -1.f }, x, z) && Proche(x, 0.f) && Proche(z, -1.5f));
		VERIFIE(!SolVise({ 0.f, 1.5f, 0.f }, { 0.f, 0.f, -1.f }, x, z));  // horizontal
		VERIFIE(!SolVise({ 0.f, 1.5f, 0.f }, { 0.f, 1.f, -1.f }, x, z));   // monte
	}

	// 6) Saisir et deplacer : le meuble ne saute pas, glisse contre un obstacle, ne sort pas.
	{
		Scene s;
		Vider(s, piece);
		s.m[0] = Boite("tenu", 1.f, 0.5f, 0.8f, 0.f, 0.f, 0);
		s.m[1] = Boite("mur", 0.5f, 0.5f, 0.8f, 1.5f, 0.f, 0);
		s.n = 2;
		Saisir(s, 0, 0.2f, 0.f);                // on tient le meuble a 20 cm de son centre
		Deplacer(s, 0.2f, 0.f);
		VERIFIE(Proche(s.m[0].x, 0.f) && Proche(s.m[0].z, 0.f)); // pas de saut
		Deplacer(s, 0.7f, 0.f);
		VERIFIE(Proche(s.m[0].x, 0.5f));
		Deplacer(s, 1.5f, 0.f);                 // viserait x = 1,3 : chevauche l'obstacle (de 1,25 a 1,75)
		VERIFIE(Proche(s.m[0].x, 0.5f));        // il reste
		Deplacer(s, 1.5f, 0.2f);                // z libre : glisse en z seulement
		VERIFIE(Proche(s.m[0].x, 0.5f) && Proche(s.m[0].z, 0.2f));
		Deplacer(s, 50.f, 50.f);                // loin hors de la piece : ne bouge pas
		VERIFIE(Proche(s.m[0].x, 0.5f) && Proche(s.m[0].z, 0.2f));
		Poser(s);
		Deplacer(s, 0.f, 0.f);                  // rien en main : rien ne bouge
		VERIFIE(Proche(s.m[0].x, 0.5f));
	}

	// 7) Teleportation : pas dans un mur, pas dans un meuble.
	{
		Scene s;
		Vider(s, piece);
		s.m[0] = Boite("t", 1.f, 0.5f, 0.8f, 0.f, 0.f, 0);
		s.n = 1;
		VERIFIE(CibleTeleport(s, 1.0f, 0.f));
		VERIFIE(!CibleTeleport(s, 0.f, 0.f));      // dans le meuble
		VERIFIE(!CibleTeleport(s, 0.55f, 0.f));    // a moins de 10 cm du meuble
		VERIFIE(!CibleTeleport(s, 2.1f, 0.f));     // trop pres du mur (limite 2,225 - 0,20 = 2,025)
		VERIFIE(!CibleTeleport(s, 0.f, 0.7f));     // trop pres du mur du fond (0,80 - 0,20 = 0,60)
	}

	// 8) Fondu : noir au sommet, un seul deplacement, fin propre.
	{
		Fondu f;
		std::memset(&f, 0, sizeof(f));
		VERIFIE(Proche(OpaciteFondu(f), 0.f));
		DemarrerFondu(f, 1.f, 2.f, 0.12f);
		int deplacements = 0;
		float maxOpacite = 0.f;
		int images = 0;
		while (f.actif && images < 1000) {
			if (AvancerFondu(f, 1.f / 72.f)) {
				++deplacements;
				VERIFIE(OpaciteFondu(f) > 0.9f); // le deplacement se fait ecran noir
			}
			if (OpaciteFondu(f) > maxOpacite) {
				maxOpacite = OpaciteFondu(f);
			}
			++images;
		}
		VERIFIE(deplacements == 1);
		VERIFIE(maxOpacite > 0.95f);
		VERIFIE(!f.actif && Proche(OpaciteFondu(f), 0.f));
		VERIFIE(images >= 17 && images <= 19); // 0,24 s a 72 images par seconde
	}

	std::printf("%d verifications, %d echec(s)\n", essais, echecs);
	return echecs == 0 ? 0 : 1;
}
