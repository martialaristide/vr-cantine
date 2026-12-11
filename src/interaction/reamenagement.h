// =============================================================================
// VR-20 : réaménager la pièce (jalon 2).
//
// Calcul pur : aucune dépendance au kit, ni à la bibliothèque standard à
// conteneurs (tableaux de taille fixe, chaînes C). Il décide :
//   - quel meuble le rayon de la main touche (Viser) ;
//   - où le rayon touche le sol (SolVise) ;
//   - si un meuble peut être posé à un endroit (Libre) : dans la pièce, sans
//     chevaucher un autre meuble ;
//   - saisir, déplacer, tourner, poser ;
//   - où l'on peut se téléporter (CibleTeleport) et le fondu qui l'accompagne.
// Le programme principal (src/piece/main.cpp) ne fait que lire l'entrée, dessiner
// et appeler ces fonctions. Repère : x = longueur de la pièce, z = largeur,
// y = hauteur ; y = 0 au sol ; la pièce est centrée sur l'origine. Mètres.
// Un meuble est une boîte posée au sol, tournée par quarts de tour : son
// emprise est toujours un rectangle aligné sur les axes.
// =============================================================================
#pragma once

#include <cmath>
#include <cstdio>
#include <cstring>

namespace vr20 {

constexpr int kMaxMeubles = 16;

struct Vec3 {
	float x, y, z;
};

struct Piece {
	float longueur; // le long de x
	float largeur;  // le long de z
	float hauteur;  // le long de y
};

struct Meuble {
	char nom[48];
	char fichier[96]; // chemin du .obj, relatif au dossier des données
	float l, p, h;    // mètres, à rotation 0 : l le long de x, p le long de z, h en hauteur
	float x, z;       // mètres : centre de l'emprise au sol
	int quarts;       // quarts de tour (0 à 3)
	bool mesure;      // faux : dimensions de substitution, pas des mesures
};

struct Scene {
	Piece piece;
	Meuble m[kMaxMeubles];
	int n;
	int saisi;       // indice du meuble tenu en main, -1 si aucun
	float decalX;    // écart entre le centre du meuble et le point du sol visé, à la saisie
	float decalZ;
};

inline float DemiX(const Meuble &m) {
	return 0.5f * ((m.quarts & 1) ? m.p : m.l);
}
inline float DemiZ(const Meuble &m) {
	return 0.5f * ((m.quarts & 1) ? m.l : m.p);
}

inline void Vider(Scene &s, const Piece &piece) {
	std::memset(&s, 0, sizeof(s));
	s.piece = piece;
	s.saisi = -1;
}

// Un meuble, centré en (x, z) avec les demi-tailles dx, dz, est-il dans la
// pièce ? (la pièce va de -longueur/2 à +longueur/2 en x, de -largeur/2 à
// +largeur/2 en z)
inline bool DansLaPiece(const Piece &p, float x, float z, float dx, float dz) {
	const float eps = 1e-4f;
	return x - dx >= -0.5f * p.longueur - eps && x + dx <= 0.5f * p.longueur + eps &&
		   z - dz >= -0.5f * p.largeur - eps && z + dz <= 0.5f * p.largeur + eps;
}

// Deux rectangles se chevauchent-ils ? Se toucher par un bord ne compte pas.
inline bool Chevauche(float x1, float z1, float dx1, float dz1, float x2, float z2, float dx2, float dz2) {
	const float eps = 1e-4f;
	return (std::fabs(x1 - x2) < dx1 + dx2 - eps) && (std::fabs(z1 - z2) < dz1 + dz2 - eps);
}

// Le meuble i peut-il être centré en (x, z) avec ce nombre de quarts de tour ?
inline bool Libre(const Scene &s, int i, float x, float z, int quarts) {
	Meuble t = s.m[i];
	t.quarts = quarts;
	const float dx = DemiX(t);
	const float dz = DemiZ(t);
	if (!DansLaPiece(s.piece, x, z, dx, dz)) {
		return false;
	}
	for (int j = 0; j < s.n; ++j) {
		if (j == i) {
			continue;
		}
		if (Chevauche(x, z, dx, dz, s.m[j].x, s.m[j].z, DemiX(s.m[j]), DemiZ(s.m[j]))) {
			return false;
		}
	}
	return true;
}

// Rayon (origine o, direction d, non nulle) contre la boîte [mn, mx] : méthode
// des plans parallèles. Renvoie la distance t d'entrée (0 si l'origine est
// dedans) dans `t`.
inline bool RayonBoite(const Vec3 &o, const Vec3 &d, const Vec3 &mn, const Vec3 &mx, float &t) {
	float tmin = 0.f;
	float tmax = 1e30f;
	const float oo[3] = { o.x, o.y, o.z };
	const float dd[3] = { d.x, d.y, d.z };
	const float lo[3] = { mn.x, mn.y, mn.z };
	const float hi[3] = { mx.x, mx.y, mx.z };
	for (int a = 0; a < 3; ++a) {
		if (std::fabs(dd[a]) < 1e-9f) {
			if (oo[a] < lo[a] || oo[a] > hi[a]) {
				return false;
			}
		}
		else {
			float t1 = (lo[a] - oo[a]) / dd[a];
			float t2 = (hi[a] - oo[a]) / dd[a];
			if (t1 > t2) {
				const float tmp = t1;
				t1 = t2;
				t2 = tmp;
			}
			if (t1 > tmin) {
				tmin = t1;
			}
			if (t2 < tmax) {
				tmax = t2;
			}
			if (tmin > tmax) {
				return false;
			}
		}
	}
	t = tmin;
	return true;
}

// Le meuble le plus proche touché par le rayon, à moins de `portee` mètres ; -1 sinon.
inline int Viser(const Scene &s, const Vec3 &o, const Vec3 &d, float portee) {
	int meilleur = -1;
	float tMeilleur = portee;
	for (int i = 0; i < s.n; ++i) {
		const Meuble &m = s.m[i];
		const Vec3 mn = { m.x - DemiX(m), 0.f, m.z - DemiZ(m) };
		const Vec3 mx = { m.x + DemiX(m), m.h, m.z + DemiZ(m) };
		float t = 0.f;
		if (RayonBoite(o, d, mn, mx, t) && t <= tMeilleur) {
			tMeilleur = t;
			meilleur = i;
		}
	}
	return meilleur;
}

// Où le rayon coupe-t-il le sol (y = 0) ? Faux si le rayon monte ou reste horizontal.
inline bool SolVise(const Vec3 &o, const Vec3 &d, float &x, float &z) {
	if (d.y > -1e-4f) {
		return false;
	}
	const float t = -o.y / d.y;
	if (t < 0.f) {
		return false;
	}
	x = o.x + d.x * t;
	z = o.z + d.z * t;
	return true;
}

// Saisir le meuble i : on retient l'écart entre son centre et le point du sol visé,
// pour qu'il ne saute pas sous la main.
inline void Saisir(Scene &s, int i, float solX, float solZ) {
	if (i < 0 || i >= s.n) {
		return;
	}
	s.saisi = i;
	s.decalX = s.m[i].x - solX;
	s.decalZ = s.m[i].z - solZ;
}

// Le meuble tenu suit le point du sol visé. Si la place est prise (autre meuble ou
// mur), on essaie de glisser le long d'un axe ; sinon il reste où il est.
inline void Deplacer(Scene &s, float solX, float solZ) {
	if (s.saisi < 0) {
		return;
	}
	Meuble &m = s.m[s.saisi];
	const float cx = solX + s.decalX;
	const float cz = solZ + s.decalZ;
	if (Libre(s, s.saisi, cx, cz, m.quarts)) {
		m.x = cx;
		m.z = cz;
	}
	else if (Libre(s, s.saisi, cx, m.z, m.quarts)) {
		m.x = cx;
	}
	else if (Libre(s, s.saisi, m.x, cz, m.quarts)) {
		m.z = cz;
	}
}

// Résultat d'un quart de tour.
enum class Rotation { Faite, RienEnMain, PasLaPlace };

// Un quart de tour du meuble tenu. Un meuble contre un mur change d'emprise en
// tournant : on le rentre vers l'intérieur juste ce qu'il faut pour qu'il tienne,
// puis on vérifie qu'il ne touche aucun autre meuble. Sinon la rotation est refusée.
inline Rotation Tourner(Scene &s) {
	if (s.saisi < 0) {
		return Rotation::RienEnMain;
	}
	Meuble &m = s.m[s.saisi];
	const int q = (m.quarts + 1) & 3;
	Meuble t = m;
	t.quarts = q;
	const float dx = DemiX(t);
	const float dz = DemiZ(t);
	const float limX = 0.5f * s.piece.longueur - dx;
	const float limZ = 0.5f * s.piece.largeur - dz;
	if (limX < 0.f || limZ < 0.f) {
		return Rotation::PasLaPlace; // plus grand que la pièce dans ce sens
	}
	float x = m.x;
	float z = m.z;
	if (x > limX) {
		x = limX;
	}
	if (x < -limX) {
		x = -limX;
	}
	if (z > limZ) {
		z = limZ;
	}
	if (z < -limZ) {
		z = -limZ;
	}
	if (!Libre(s, s.saisi, x, z, q)) {
		return Rotation::PasLaPlace;
	}
	// Le meuble a pu être rentré : on décale aussi l'écart de saisie, pour qu'il
	// ne saute pas à l'image suivante.
	s.decalX += x - m.x;
	s.decalZ += z - m.z;
	m.quarts = q;
	m.x = x;
	m.z = z;
	return Rotation::Faite;
}

inline void Poser(Scene &s) {
	s.saisi = -1;
}

// Peut-on se téléporter en (x, z) ? Dans la pièce, à 20 cm au moins des murs, et
// pas dans un meuble (marge de 10 cm autour des meubles).
inline bool CibleTeleport(const Scene &s, float x, float z) {
	const float marge = 0.20f;
	if (std::fabs(x) > 0.5f * s.piece.longueur - marge || std::fabs(z) > 0.5f * s.piece.largeur - marge) {
		return false;
	}
	for (int j = 0; j < s.n; ++j) {
		if (std::fabs(x - s.m[j].x) < DemiX(s.m[j]) + 0.10f && std::fabs(z - s.m[j].z) < DemiZ(s.m[j]) + 0.10f) {
			return false;
		}
	}
	return true;
}

// Le fondu de la téléportation : noir en `duree` secondes, déplacement au
// sommet, retour en `duree` secondes. Le déplacement se fait pendant que l'écran
// est noir : on ne voit jamais l'image glisser.
struct Fondu {
	bool actif;
	bool deplace; // le déplacement a eu lieu
	float t;      // temps écoulé
	float duree;  // durée de chaque moitié
	float cx, cz; // destination
};

inline void DemarrerFondu(Fondu &f, float cx, float cz, float duree) {
	f.actif = true;
	f.deplace = false;
	f.t = 0.f;
	f.duree = duree;
	f.cx = cx;
	f.cz = cz;
}

// Avance de dt secondes. Renvoie vrai à l'image où il faut déplacer la tête.
inline bool AvancerFondu(Fondu &f, float dt) {
	if (!f.actif) {
		return false;
	}
	f.t += dt;
	bool aDeplacer = false;
	if (!f.deplace && f.t >= f.duree) {
		f.deplace = true;
		aDeplacer = true;
	}
	if (f.t >= 2.f * f.duree) {
		f.actif = false;
	}
	return aDeplacer;
}

// Opacité du noir : 0 = rien, 1 = tout noir.
inline float OpaciteFondu(const Fondu &f) {
	if (!f.actif) {
		return 0.f;
	}
	const float u = f.t / f.duree;
	const float a = (u <= 1.f) ? u : (2.f - u);
	return a < 0.f ? 0.f : (a > 1.f ? 1.f : a);
}

// Lit le fichier des objets. Une ligne par meuble :
//   nom fichier.obj longueur_cm profondeur_cm hauteur_cm x_cm z_cm quarts_de_tour oui|non
// (« oui » = cotes mesurées au ruban, « non » = dimensions de substitution).
// Lignes vides et lignes commençant par # ignorées. Renvoie le nombre de meubles lus.
inline int ChargerObjets(const char *chemin, Scene &s) {
	FILE *f = std::fopen(chemin, "r");
	if (f == nullptr) {
		return 0;
	}
	char ligne[400];
	while (s.n < kMaxMeubles && std::fgets(ligne, sizeof(ligne), f) != nullptr) {
		const char *c = ligne;
		while (*c == ' ' || *c == '\t') {
			++c;
		}
		if (*c == '#' || *c == '\n' || *c == '\r' || *c == '\0') {
			continue;
		}
		Meuble m;
		std::memset(&m, 0, sizeof(m));
		float l = 0.f, p = 0.f, h = 0.f, x = 0.f, z = 0.f;
		int q = 0;
		char mes[8] = {};
		if (std::sscanf(c, "%47s %95s %f %f %f %f %f %d %7s", m.nom, m.fichier, &l, &p, &h, &x, &z, &q, mes) != 9) {
			continue;
		}
		if (l <= 0.f || p <= 0.f || h <= 0.f) {
			continue;
		}
		m.l = l * 0.01f;
		m.p = p * 0.01f;
		m.h = h * 0.01f;
		m.x = x * 0.01f;
		m.z = z * 0.01f;
		m.quarts = q & 3;
		m.mesure = (std::strcmp(mes, "oui") == 0);
		s.m[s.n++] = m;
	}
	std::fclose(f);
	return s.n;
}

} // namespace vr20
