// VR-20, jalon 3 : le panneau lisible dans l'espace. Calcul pur, aucun kit nécessaire.
//
// Le panneau est posé sur un mur, face aux z positifs, au centre (cx, cy, zp). Son texte est
// dessiné avec une police de 5 x 7 cases, en majuscules, comme une enseigne : chaque case
// allumée devient un pavé dans la scène (voir main.cpp). Ce fichier décide TROIS choses :
//   1. la hauteur des lettres, à partir de la distance de lecture et de la résolution réelle
//      de l'œil (pixels par degré), pour que la lettre couvre au moins 20 pixels ;
//   2. depuis où le panneau se lit (dos, trop près, vu), comme à l'exercice 2 du chapitre 14 ;
//   3. les pavés à dessiner, fusionnés en rectangles pour limiter le nombre de dessins.
//
// Les nombres viennent du cours : une lettre lisible occupe environ un degré (hauteur minimale
// = distance / 57), le seuil pratique est de 20 pixels de hauteur de lettre, et en dessous de
// 50 cm les yeux convergent trop. Rien ici n'est une mesure de la cantine : les distances
// viennent de la pièce, la résolution est lue sur la session au lancement.
#pragma once

#include <cmath>
#include <cstdio>
#include <cstring>

namespace vr20 {

constexpr float kPi = 3.14159265358979f;
constexpr int kLignesMax = 4;
constexpr int kColonnesMax = 40;
constexpr int kCaracteresMax = 100; // le cours : un panneau de réalité virtuelle porte cent caractères au plus
constexpr int kPavesMax = 4096;
constexpr float kPixelsLisibles = 20.f; // hauteur de lettre minimale en pixels
constexpr float kDistanceMinimale = 0.5f; // en dessous, les yeux convergent trop

struct Pave {
	float x0, y0, x1, y1; // rectangle dans le plan du panneau, en mètres, origine au centre, y vers le haut
};

struct Panneau {
	char lignes[kLignesMax][kColonnesMax + 1];
	int nLignes;
	float cx, cy, zp;   // centre du panneau et plan du mur (monde, en mètres)
	float lettre;       // hauteur d'une lettre, en mètres
	float largeur;      // largeur du panneau, en mètres
	float hauteur;      // hauteur du panneau, en mètres
	Pave paves[kPavesMax];
	int nPaves;
};

// ── La police : 7 lignes de 5 bits par caractère (bit 4 = colonne de gauche). ───────────────
inline const unsigned char *Glyphe(char c) {
	static const unsigned char vide[7] = { 0, 0, 0, 0, 0, 0, 0 };
	static const unsigned char chiffres[10][7] = {
		{ 0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E }, { 0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E },
		{ 0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F }, { 0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E },
		{ 0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02 }, { 0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E },
		{ 0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E }, { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 },
		{ 0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E }, { 0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C },
	};
	static const unsigned char lettres[26][7] = {
		{ 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 }, { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E },
		{ 0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E }, { 0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E },
		{ 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F }, { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10 },
		{ 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F }, { 0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 },
		{ 0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E }, { 0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C },
		{ 0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11 }, { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F },
		{ 0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11 }, { 0x11, 0x11, 0x19, 0x15, 0x13, 0x11, 0x11 },
		{ 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E }, { 0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10 },
		{ 0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D }, { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 },
		{ 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E }, { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 },
		{ 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E }, { 0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04 },
		{ 0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A }, { 0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11 },
		{ 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04 }, { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F },
	};
	static const unsigned char point[7] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C };
	static const unsigned char virgule[7] = { 0x00, 0x00, 0x00, 0x00, 0x0C, 0x04, 0x08 };
	static const unsigned char tiret[7] = { 0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00 };
	static const unsigned char deuxPoints[7] = { 0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00 };
	static const unsigned char plus[7] = { 0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00 };
	static const unsigned char egal[7] = { 0x00, 0x00, 0x1F, 0x00, 0x1F, 0x00, 0x00 };
	static const unsigned char barre[7] = { 0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10 };
	static const unsigned char parG[7] = { 0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02 };
	static const unsigned char parD[7] = { 0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08 };
	static const unsigned char apostrophe[7] = { 0x04, 0x04, 0x08, 0x00, 0x00, 0x00, 0x00 };
	static const unsigned char exclam[7] = { 0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04 };
	static const unsigned char interro[7] = { 0x0E, 0x11, 0x01, 0x02, 0x04, 0x00, 0x04 };

	if (c >= '0' && c <= '9') return chiffres[c - '0'];
	if (c >= 'A' && c <= 'Z') return lettres[c - 'A'];
	switch (c) {
	case ' ': return vide;
	case '.': return point;
	case ',': return virgule;
	case '-': return tiret;
	case ':': return deuxPoints;
	case '+': return plus;
	case '=': return egal;
	case '/': return barre;
	case '(': return parG;
	case ')': return parD;
	case '\'': return apostrophe;
	case '!': return exclam;
	default: return interro; // tout caractère inconnu devient un point d'interrogation, visible
	}
}

// ── Le texte : majuscules, sans accent (une enseigne), au plus cent caractères. ─────────────
// Convertit un texte UTF-8 : les lettres accentuées perdent leur accent, les minuscules passent
// en majuscules. Renvoie le nombre de caractères écrits dans `sortie`.
inline int Normaliser(const char *entree, char *sortie, int capacite) {
	int n = 0;
	for (const unsigned char *p = reinterpret_cast<const unsigned char *>(entree); *p != 0 && n + 1 < capacite; ++p) {
		char c = static_cast<char>(*p);
		if (*p == 0xC3 && p[1] != 0) { // lettre accentuée latine, codée sur deux octets
			++p;
			const unsigned char s = *p;
			if ((s >= 0xA0 && s <= 0xA5) || (s >= 0x80 && s <= 0x85)) c = 'A';
			else if (s == 0xA7 || s == 0x87) c = 'C';
			else if ((s >= 0xA8 && s <= 0xAB) || (s >= 0x88 && s <= 0x8B)) c = 'E';
			else if ((s >= 0xAC && s <= 0xAF) || (s >= 0x8C && s <= 0x8F)) c = 'I';
			else if ((s >= 0xB2 && s <= 0xB6) || (s >= 0x92 && s <= 0x96)) c = 'O';
			else if ((s >= 0xB9 && s <= 0xBC) || (s >= 0x99 && s <= 0x9C)) c = 'U';
			else c = '?';
		}
		else if (c >= 'a' && c <= 'z') {
			c = static_cast<char>(c - 'a' + 'A');
		}
		else if (static_cast<unsigned char>(c) >= 0x80) {
			continue; // un octet de suite d'un caractère qu'on ne sait pas écrire
		}
		sortie[n++] = c;
	}
	sortie[n] = '\0';
	return n;
}

// Lit le texte du panneau : une ligne du fichier = une ligne du panneau (4 au plus), les lignes
// vides et celles qui commencent par # sont ignorées. Renvoie le nombre de caractères gardés ;
// ce qui dépasse 100 caractères au total, ou 40 par ligne, est coupé. `coupe` dit si on a coupé.
inline int ChargerTexte(const char *chemin, Panneau &p, bool *coupe = nullptr) {
	p.nLignes = 0;
	if (coupe != nullptr) *coupe = false;
	std::FILE *f = std::fopen(chemin, "r");
	if (f == nullptr) return -1;
	char ligne[256];
	int total = 0;
	while (p.nLignes < kLignesMax && std::fgets(ligne, sizeof(ligne), f) != nullptr) {
		char brut[256];
		std::snprintf(brut, sizeof(brut), "%s", ligne);
		// retire fin de ligne
		for (int i = static_cast<int>(std::strlen(brut)) - 1; i >= 0 && (brut[i] == '\n' || brut[i] == '\r'); --i) brut[i] = '\0';
		if (brut[0] == '\0' || brut[0] == '#') continue;
		char propre[256];
		int n = Normaliser(brut, propre, sizeof(propre));
		if (n > kColonnesMax) { n = kColonnesMax; propre[n] = '\0'; if (coupe != nullptr) *coupe = true; }
		if (total + n > kCaracteresMax) { n = kCaracteresMax - total; propre[n] = '\0'; if (coupe != nullptr) *coupe = true; }
		if (n <= 0) continue;
		std::snprintf(p.lignes[p.nLignes], sizeof(p.lignes[p.nLignes]), "%s", propre);
		++p.nLignes;
		total += n;
	}
	std::fclose(f);
	return total;
}

// ── La lisibilité : les formules des exercices 1 et 2 du chapitre 14. ───────────────────────
// Densité d'un œil : pixels par degré de champ horizontal.
inline float PixelsParDegre(float pixelsLargeur, float champDegres) {
	return (champDegres > 0.f) ? pixelsLargeur / champDegres : 0.f;
}

// Combien de pixels couvre une lettre de hauteur h (m) vue à la distance d (m) ?
inline float PixelsLettre(float h, float d, float ppd) {
	const float angle = 2.f * std::atan(h / (2.f * d)) * 180.f / kPi; // en degrés
	return angle * ppd;
}

// La hauteur qui couvre exactement kPixelsLisibles pixels à la distance d : 2 d tan(A / 2), A = 20 / ppd.
inline float HauteurLettreMin(float d, float ppd) {
	const float aDegres = kPixelsLisibles / ppd;
	return 2.f * d * std::tan(aDegres * 0.5f * kPi / 180.f);
}

// La règle du cours sans tableau : une lettre lisible occupe environ un degré, h = d / 57.
inline float HauteurLettreRegle(float d) {
	return d / 57.f;
}

enum class Verdict { Illisible, Penible, Lisible };

inline Verdict VerdictPixels(float pixels) {
	if (pixels < 12.f) return Verdict::Illisible;
	if (pixels < kPixelsLisibles) return Verdict::Penible;
	return Verdict::Lisible;
}

inline const char *NomVerdict(Verdict v) {
	return (v == Verdict::Illisible) ? "ILLISIBLE" : (v == Verdict::Penible) ? "PENIBLE" : "LISIBLE";
}

// D'où se lit le panneau : DOS si l'œil est derrière le plan du mur (ou dans son plan), TROP_PRES
// à moins de 50 cm, sinon VU. Le panneau regarde vers les z positifs.
enum class Poste { Dos, TropPres, Vu };

inline float DistancePanneau(const Panneau &p, float ex, float ey, float ez) {
	const float dx = ex - p.cx, dy = ey - p.cy, dz = ez - p.zp;
	return std::sqrt(dx * dx + dy * dy + dz * dz);
}

inline Poste PosteVisiteur(const Panneau &p, float ex, float ey, float ez) {
	if (ez - p.zp <= 0.f) return Poste::Dos;
	if (DistancePanneau(p, ex, ey, ez) < kDistanceMinimale) return Poste::TropPres;
	return Poste::Vu;
}

inline const char *NomPoste(Poste v) {
	return (v == Poste::Dos) ? "DOS" : (v == Poste::TropPres) ? "TROP_PRES" : "VU";
}

// ── La construction : taille des lettres et pavés. ──────────────────────────────────────────
// `distanceMax` : la plus grande distance de lecture, en mètres (la hauteur de lettre doit se lire
// de la plus lointaine place). `ppd` : pixels par degré de l'œil. La lettre prend la plus grande
// des deux hauteurs : celle de 20 pixels et celle de la règle d / 57.
inline void Construire(Panneau &p, float distanceMax, float ppd) {
	const float parPixels = (ppd > 0.f) ? HauteurLettreMin(distanceMax, ppd) : 0.f;
	const float parRegle = HauteurLettreRegle(distanceMax);
	p.lettre = (parPixels > parRegle) ? parPixels : parRegle;
	const float u = p.lettre / 7.f; // côté d'une case
	const float avance = 6.f * u;   // 5 cases de lettre + 1 d'espace
	const float interligne = 10.f * u; // 7 cases de lettre + 3 d'espace

	int colonnes = 0;
	for (int l = 0; l < p.nLignes; ++l) {
		const int n = static_cast<int>(std::strlen(p.lignes[l]));
		if (n > colonnes) colonnes = n;
	}
	const float marge = 3.f * u;
	const float largeurTexte = (colonnes > 0) ? (colonnes * avance - u) : 0.f;
	const float hauteurTexte = (p.nLignes > 0) ? (p.nLignes * interligne - 3.f * u) : 0.f;
	p.largeur = largeurTexte + 2.f * marge;
	p.hauteur = hauteurTexte + 2.f * marge;

	p.nPaves = 0;
	for (int l = 0; l < p.nLignes; ++l) {
		const int n = static_cast<int>(std::strlen(p.lignes[l]));
		const float largeurLigne = n * avance - u;
		const float xDebut = -0.5f * largeurLigne; // chaque ligne est centrée
		const float yHaut = 0.5f * hauteurTexte - l * interligne; // haut de la ligne l
		for (int c = 0; c < n; ++c) {
			const unsigned char *g = Glyphe(p.lignes[l][c]);
			const float x0 = xDebut + c * avance;
			// rectangles ouverts de la rangée précédente : (colonne début, colonne fin, indice du pavé)
			int ouvDebut[7], ouvFin[7], ouvIdx[7], nOuv = 0;
			for (int r = 0; r < 7; ++r) {
				int nouvDebut[7], nouvFin[7], nouvIdx[7], nNouv = 0;
				int k = 0;
				while (k < 5) {
					if (g[r] & (1 << (4 - k))) {
						int j = k;
						while (j + 1 < 5 && (g[r] & (1 << (4 - (j + 1))))) ++j;
						// la même plage dans la rangée précédente ? on allonge le pavé vers le bas.
						int idx = -1;
						for (int o = 0; o < nOuv; ++o) {
							if (ouvDebut[o] == k && ouvFin[o] == j) idx = ouvIdx[o];
						}
						if (idx >= 0) {
							p.paves[idx].y0 = yHaut - (r + 1) * u;
						}
						else if (p.nPaves < kPavesMax) {
							idx = p.nPaves++;
							p.paves[idx] = { x0 + k * u, yHaut - (r + 1) * u, x0 + (j + 1) * u, yHaut - r * u };
						}
						if (idx >= 0 && nNouv < 7) {
							nouvDebut[nNouv] = k; nouvFin[nNouv] = j; nouvIdx[nNouv] = idx; ++nNouv;
						}
						k = j + 1;
					}
					else {
						++k;
					}
				}
				nOuv = nNouv;
				for (int o = 0; o < nNouv; ++o) { ouvDebut[o] = nouvDebut[o]; ouvFin[o] = nouvFin[o]; ouvIdx[o] = nouvIdx[o]; }
			}
		}
	}
}

} // namespace vr20
