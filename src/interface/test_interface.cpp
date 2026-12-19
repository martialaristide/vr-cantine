// Tests du panneau (panneau.h) et du son placé (son.h). Aucun kit nécessaire.
// Construire et lancer :
//   clang++ -std=c++17 -Wall -Wextra -I ../interaction test_interface.cpp -o test_interface && ./test_interface
#include "panneau.h"
#include "son.h"

#include <cstdio>
#include <cstring>
#include <cstdlib>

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

static bool Proche(float a, float b, float eps = 1e-3f) {
	return std::fabs(a - b) < eps;
}

static vr20::Panneau gP; // grand : 4096 pavés, trop pour la pile

int main() {
	using namespace vr20;

	// ── 1. Le texte : majuscules, sans accent ────────────────────────────────────
	{
		char s[64];
		int n = Normaliser("Saisis un meuble : \xC3\xA9t\xC3\xA9, \xC3\xA0 l'\xC3\xA9""cart, \xC3\xA7""a", s, sizeof(s));
		VERIFIE(std::strcmp(s, "SAISIS UN MEUBLE : ETE, A L'ECART, CA") == 0);
		VERIFIE(n == static_cast<int>(std::strlen(s)));
		Normaliser("\xC3\x80 \xC3\x89 \xC3\x87", s, sizeof(s));
		VERIFIE(std::strcmp(s, "A E C") == 0);
		char petit[4];
		VERIFIE(Normaliser("abcdef", petit, sizeof(petit)) == 3); // la capacité est respectée
		VERIFIE(Glyphe('a') == Glyphe('?'));                      // une minuscule non convertie devient '?'
		VERIFIE(Glyphe('A')[3] == 0x1F && Glyphe('A')[0] == 0x0E);
		VERIFIE(Glyphe(' ')[3] == 0);
	}

	// ── 2. La lisibilité : les nombres du cours et de l'exercice 1 ─────────────────
	{
		const float ppd = 2080.f / 97.f; // un casque de 2080 pixels sur 97 degrés : 21,44 pixels par degré
		VERIFIE(Proche(ppd, 21.443f, 0.01f));
		VERIFIE(Proche(PixelsLettre(0.030f, 1.5f, ppd), 24.57f, 0.05f)); // LISIBLE
		VERIFIE(VerdictPixels(PixelsLettre(0.030f, 1.5f, ppd)) == Verdict::Lisible);
		VERIFIE(Proche(PixelsLettre(0.020f, 1.5f, ppd), 16.38f, 0.05f)); // PENIBLE
		VERIFIE(VerdictPixels(PixelsLettre(0.020f, 1.5f, ppd)) == Verdict::Penible);
		VERIFIE(Proche(PixelsLettre(0.005f, 0.5f, ppd), 12.28f, 0.05f)); // PENIBLE à 12,3
		VERIFIE(VerdictPixels(PixelsLettre(0.001f, 1.5f, ppd)) == Verdict::Illisible);
		// la hauteur minimale couvre exactement 20 pixels : 24,4 mm à 1,5 m
		VERIFIE(Proche(HauteurLettreMin(1.5f, ppd), 0.0244f, 0.0002f));
		VERIFIE(Proche(PixelsLettre(HauteurLettreMin(1.5f, ppd), 1.5f, ppd), 20.f, 0.01f));
		// la règle sans tableau : distance / 57 (à 1,5 m, 26 mm)
		VERIFIE(Proche(HauteurLettreRegle(1.5f), 0.0263f, 0.0002f));
		// deux fois plus loin, deux fois plus haut pour rester lisible
		VERIFIE(Proche(HauteurLettreMin(3.f, ppd) / HauteurLettreMin(1.5f, ppd), 2.f, 0.01f));
		VERIFIE(Proche(PixelsParDegre(640.f, 80.f), 8.f));
	}

	// ── 3. D'où se lit le panneau ─────────────────────────────────────────────────
	{
		Panneau p;
		std::memset(&p, 0, sizeof(p.lignes));
		p.cx = 0.f;
		p.cy = 2.f;
		p.zp = -0.78f;
		VERIFIE(PosteVisiteur(p, 0.f, 1.6f, 0.f) == Poste::Vu);
		VERIFIE(Proche(DistancePanneau(p, 0.f, 1.6f, 0.f), std::sqrt(0.16f + 0.78f * 0.78f), 1e-4f));
		VERIFIE(PosteVisiteur(p, 0.f, 1.6f, -1.f) == Poste::Dos);   // derrière le mur
		VERIFIE(PosteVisiteur(p, 0.f, 1.6f, p.zp) == Poste::Dos);   // dans le plan : pas de face
		VERIFIE(PosteVisiteur(p, 0.f, 2.0f, p.zp + 0.49f) == Poste::TropPres);
		VERIFIE(PosteVisiteur(p, 0.f, 2.0f, p.zp + 0.51f) == Poste::Vu);
	}

	// ── 4. La construction : taille des lettres, pavés ─────────────────────────────
	{
		const float ppd = 2080.f / 97.f;
		std::snprintf(gP.lignes[0], sizeof(gP.lignes[0]), "SAISIR : CLIC DROIT");
		std::snprintf(gP.lignes[1], sizeof(gP.lignes[1]), "TOURNER : R");
		std::snprintf(gP.lignes[2], sizeof(gP.lignes[2]), "ALLER : CLIC GAUCHE");
		gP.nLignes = 3;
		Construire(gP, 2.5f, ppd);
		// la lettre est au moins aussi haute que les deux règles
		VERIFIE(gP.lettre >= HauteurLettreMin(2.5f, ppd) - 1e-6f);
		VERIFIE(gP.lettre >= HauteurLettreRegle(2.5f) - 1e-6f);
		// et elle couvre au moins 20 pixels de la place la plus lointaine
		VERIFIE(PixelsLettre(gP.lettre, 2.5f, ppd) >= 20.f - 0.01f);
		// avec un casque deux fois moins dense, les lettres sont deux fois plus hautes (formule des 20 pixels)
		VERIFIE(Proche(HauteurLettreMin(2.5f, ppd / 2.f) / HauteurLettreMin(2.5f, ppd), 2.f, 0.01f));
		VERIFIE(gP.nPaves > 0 && gP.nPaves < kPavesMax);

		// Aucun pavé ne sort du panneau.
		bool dedans = true;
		for (int i = 0; i < gP.nPaves; ++i) {
			const Pave &b = gP.paves[i];
			if (b.x0 < -0.5f * gP.largeur || b.x1 > 0.5f * gP.largeur || b.y0 < -0.5f * gP.hauteur ||
				b.y1 > 0.5f * gP.hauteur || b.x1 <= b.x0 || b.y1 <= b.y0) {
				dedans = false;
			}
		}
		VERIFIE(dedans);

		// La fusion en rectangles ne perd rien et n'invente rien : on repasse chaque pavé sur la grille
		// de cases et on compare avec les bits des glyphes.
		const float u = gP.lettre / 7.f;
		const float avance = 6.f * u;
		const float interligne = 10.f * u;
		const float hauteurTexte = gP.nLignes * interligne - 3.f * u;
		int casesAllumees = 0, casesTrouvees = 0, surplus = 0;
		for (int l = 0; l < gP.nLignes; ++l) {
			const int n = static_cast<int>(std::strlen(gP.lignes[l]));
			const float xDebut = -0.5f * (n * avance - u);
			const float yHaut = 0.5f * hauteurTexte - l * interligne;
			for (int c = 0; c < n; ++c) {
				const unsigned char *g = Glyphe(gP.lignes[l][c]);
				for (int r = 0; r < 7; ++r) {
					for (int k = 0; k < 5; ++k) {
						const bool allumee = (g[r] & (1 << (4 - k))) != 0;
						const float cx = xDebut + c * avance + (k + 0.5f) * u;
						const float cy = yHaut - (r + 0.5f) * u;
						int couvertures = 0;
						for (int i = 0; i < gP.nPaves; ++i) {
							const Pave &b = gP.paves[i];
							if (cx > b.x0 && cx < b.x1 && cy > b.y0 && cy < b.y1) ++couvertures;
						}
						if (allumee) {
							++casesAllumees;
							if (couvertures == 1) ++casesTrouvees;
						}
						else if (couvertures != 0) {
							++surplus;
						}
					}
				}
			}
		}
		VERIFIE(casesAllumees > 0);
		VERIFIE(casesTrouvees == casesAllumees); // chaque case allumée est couverte une seule fois
		VERIFIE(surplus == 0);                   // aucune case éteinte n'est couverte
		VERIFIE(gP.nPaves < casesAllumees);      // la fusion réduit bien le nombre de dessins
		std::printf("  panneau : %d pave(s) pour %d case(s) allumee(s), lettre %.1f mm, %.2f x %.2f m\n", gP.nPaves,
					casesAllumees, gP.lettre * 1000.f, gP.largeur, gP.hauteur);
	}

	// ── 5. Le fichier du texte : cent caractères au plus, quatre lignes au plus ───────
	{
		const char *nom = "test_panneau_tmp.txt";
		std::FILE *f = std::fopen(nom, "w");
		VERIFIE(f != nullptr);
		if (f != nullptr) {
			std::fputs("# commentaire ignoré\n", f);
			std::fputs("\n", f);
			std::fputs("Saisir : clic droit\n", f);
			std::fputs("Tourner : touche R\n", f);
			std::fputs("Aller : clic gauche au sol\n", f);
			std::fputs("quatre\ncinq ligne en trop\n", f);
			std::fclose(f);
		}
		bool coupe = false;
		const int total = ChargerTexte(nom, gP, &coupe);
		VERIFIE(gP.nLignes == 4);
		VERIFIE(std::strcmp(gP.lignes[0], "SAISIR : CLIC DROIT") == 0);
		VERIFIE(total == 19 + 18 + 26 + 6);
		VERIFIE(!coupe);
		f = std::fopen(nom, "w");
		if (f != nullptr) {
			for (int i = 0; i < 3; ++i) {
				std::fputs("xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", f); // 52 caractères : coupé à 40
			}
			std::fclose(f);
		}
		const int total2 = ChargerTexte(nom, gP, &coupe);
		VERIFIE(total2 <= kCaracteresMax);
		VERIFIE(coupe);
		VERIFIE(std::strlen(gP.lignes[0]) == 40);
		std::remove(nom);
		VERIFIE(ChargerTexte("fichier_qui_n_existe_pas.txt", gP, &coupe) < 0);
	}

	// ── 6. Le son : position de l'auditeur, gain, occlusion à trois rayons ─────────────
	{
		const Vec3 tete = { 0.f, 1.6f, 0.f };
		const Vec3 a = PositionAuditeur(tete, -1.f, 2.f); // téléporté : le décalage s'ajoute à la tête
		VERIFIE(Proche(a.x, -1.f) && Proche(a.y, 1.6f) && Proche(a.z, 2.f));
		// sans le décalage, la distance à la source serait fausse : c'est l'oubli de l'exercice 8
		const Vec3 source = { -1.f, 1.0f, 2.f };
		VERIFIE(Distance(a, source) < Distance(tete, source));

		VERIFIE(Proche(GainInverse(0.5f, 1.f, 20.f), 1.f));   // sous la distance minimale : pas de gain énorme
		VERIFIE(Proche(GainInverse(0.01f, 1.f, 20.f), 1.f));  // à un centimètre, le gain reste 1, pas 100
		VERIFIE(Proche(GainInverse(2.f, 1.f, 20.f), 0.5f));
		VERIFIE(Proche(GainInverse(20.f, 1.f, 20.f), 0.05f)); // à distMax exactement, le son passe encore
		VERIFIE(Proche(GainInverse(20.01f, 1.f, 20.f), 0.f));

		Scene s;
		std::memset(&s, 0, sizeof(s));
		s.n = 1;
		std::snprintf(s.m[0].nom, sizeof(s.m[0].nom), "table");
		s.m[0].l = 1.f; s.m[0].p = 1.f; s.m[0].h = 1.f;
		s.m[0].x = 0.f; s.m[0].z = 0.f;
		SourceSon son = { { -2.f, 0.5f, 0.f }, 1.f, 20.f, 0.3f };
		// derrière le meuble : les trois rayons passent à travers
		VERIFIE(RayonsBloques(s, { 2.f, 0.5f, 0.f }, son) == 3);
		VERIFIE(Proche(Occlusion(3), 1.f));
		// en terrain découvert : aucun
		VERIFIE(RayonsBloques(s, { 2.f, 0.5f, 3.f }, son) == 0);
		VERIFIE(Proche(Occlusion(0), 0.f));
		// au bord du meuble : un rayon sur trois, donc une transition par paliers (1/3)
		VERIFIE(RayonsBloques(s, { 2.f, 0.5f, 1.5f }, son) == 1);
		VERIFIE(Proche(Occlusion(1), 1.f / 3.f));
		// un meuble plus bas que le rayon ne cache rien : la tête à 1,6 m, la source à 1 m, la table à 0,9 m
		s.m[0].h = 0.9f;
		SourceSon haute = { { -2.f, 1.0f, 0.f }, 1.f, 20.f, 0.3f };
		VERIFIE(RayonsBloques(s, { 2.f, 1.6f, 0.f }, haute) == 0);
		// aucun meuble : aucun rayon bloqué
		s.n = 0;
		VERIFIE(RayonsBloques(s, { 2.f, 0.5f, 0.f }, son) == 0);
	}

	std::printf("%d verifications, %d echec(s)\n", essais, echecs);
	return (echecs == 0) ? 0 : 1;
}
