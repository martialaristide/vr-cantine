// =============================================================================
// VR-20 : croisements entre le circuit propre et le circuit sale (jalon 3).
//
// Décision 2 (DECISIONS.md) : tout point commun entre un segment du circuit des
// aliments propres et un segment du circuit de la vaisselle sale est un
// croisement. On enregistre son type :
//   - Franc         : les deux segments se traversent, en un point intérieur à
//                     chacun ;
//   - Contact       : l'extrémité d'un segment touche l'intérieur de l'autre ;
//   - Superposition : les deux segments sont sur la même droite et partagent un
//                     tronçon de longueur non nulle ;
//   - PosteCommun   : les deux segments ont une extrémité en commun, donc les
//                     deux circuits passent par le même poste.
//
// Vue du dessus, coordonnées entières en centimètres. Le calcul n'utilise que
// des produits vectoriels sur des entiers : il est exact, sans tolérance à
// régler. Calcul pur : aucune dépendance au kit.
// =============================================================================
#pragma once

namespace vr20 {

struct PointCm {
	int x, y;
};

struct SegmentCm {
	PointCm a, b;
};

enum class TypeCroisement { Aucun, Franc, Contact, Superposition, PosteCommun };

inline const char *NomType(TypeCroisement t) {
	switch (t) {
	case TypeCroisement::Franc: return "franc";
	case TypeCroisement::Contact: return "contact";
	case TypeCroisement::Superposition: return "superposition";
	case TypeCroisement::PosteCommun: return "poste commun";
	default: return "aucun";
	}
}

inline int MinI(int a, int b) { return a < b ? a : b; }
inline int MaxI(int a, int b) { return a > b ? a : b; }

inline bool Egaux(PointCm p, PointCm q) {
	return p.x == q.x && p.y == q.y;
}

// Produit vectoriel (b - a) x (c - a). Positif : c est à gauche quand on va de
// a vers b. Négatif : à droite. Nul : a, b et c sont alignés.
// En long long : avec des centimètres jusqu'à 100 000 (1 km), le produit
// atteint 10^10, trop grand pour un int.
inline long long Vectoriel(PointCm a, PointCm b, PointCm c) {
	return (long long)(b.x - a.x) * (c.y - a.y) - (long long)(b.y - a.y) * (c.x - a.x);
}

inline int Signe(long long v) {
	return (v > 0) - (v < 0);
}

// c est-il entre a et b ? À n'appeler que si a, b et c sont alignés : il suffit
// alors que c soit dans le rectangle qui a [a, b] pour diagonale.
inline bool DansBoite(PointCm a, PointCm b, PointCm c) {
	return MinI(a.x, b.x) <= c.x && c.x <= MaxI(a.x, b.x) &&
	       MinI(a.y, b.y) <= c.y && c.y <= MaxI(a.y, b.y);
}

// Les deux segments ont-ils au moins un point commun ?
inline bool SeTouchent(SegmentCm s, SegmentCm t) {
	const int o1 = Signe(Vectoriel(s.a, s.b, t.a));
	const int o2 = Signe(Vectoriel(s.a, s.b, t.b));
	const int o3 = Signe(Vectoriel(t.a, t.b, s.a));
	const int o4 = Signe(Vectoriel(t.a, t.b, s.b));
	// Cas général : t.a et t.b de part et d'autre de s, et s.a et s.b de part
	// et d'autre de t.
	if (o1 * o2 < 0 && o3 * o4 < 0)
		return true;
	// Sinon, un point commun ne peut être qu'une extrémité posée sur l'autre
	// segment.
	if (o1 == 0 && DansBoite(s.a, s.b, t.a)) return true;
	if (o2 == 0 && DansBoite(s.a, s.b, t.b)) return true;
	if (o3 == 0 && DansBoite(t.a, t.b, s.a)) return true;
	if (o4 == 0 && DansBoite(t.a, t.b, s.b)) return true;
	return false;
}

// Alignés sur la même droite, avec un tronçon commun de longueur non nulle ?
inline bool SeSuperposent(SegmentCm s, SegmentCm t) {
	if (Vectoriel(s.a, s.b, t.a) != 0 || Vectoriel(s.a, s.b, t.b) != 0 ||
	    Vectoriel(t.a, t.b, s.a) != 0 || Vectoriel(t.a, t.b, s.b) != 0)
		return false;
	// Les quatre points sont sur une même droite : on compare les intervalles
	// le long de l'axe où les segments s'étendent le plus (sur l'autre axe, une
	// droite verticale ou horizontale ne varierait pas).
	const int dx = MaxI(MaxI(s.a.x, s.b.x), MaxI(t.a.x, t.b.x)) - MinI(MinI(s.a.x, s.b.x), MinI(t.a.x, t.b.x));
	const int dy = MaxI(MaxI(s.a.y, s.b.y), MaxI(t.a.y, t.b.y)) - MinI(MinI(s.a.y, s.b.y), MinI(t.a.y, t.b.y));
	const bool surX = dx >= dy;
	const int s1 = surX ? s.a.x : s.a.y, s2 = surX ? s.b.x : s.b.y;
	const int t1 = surX ? t.a.x : t.a.y, t2 = surX ? t.b.x : t.b.y;
	const int debut = MaxI(MinI(s1, s2), MinI(t1, t2));
	const int fin = MinI(MaxI(s1, s2), MaxI(t1, t2));
	return debut < fin; // debut == fin : un seul point commun, pas un tronçon
}

// Le type de croisement entre un segment du circuit propre (s) et un segment du
// circuit sale (t). L'ordre des tests compte :
//   1. aucun point commun          -> Aucun ;
//   2. tronçon commun              -> Superposition (même si une extrémité est
//                                     partagée) ;
//   3. une extrémité partagée      -> PosteCommun ;
//   4. traversée par l'intérieur   -> Franc ;
//   5. tout autre point commun     -> Contact (une extrémité sur l'intérieur de
//                                     l'autre segment).
// Le résultat ne dépend ni de l'ordre des deux segments, ni du sens de parcours.
inline TypeCroisement ClasserSegments(SegmentCm s, SegmentCm t) {
	if (!SeTouchent(s, t))
		return TypeCroisement::Aucun;
	if (SeSuperposent(s, t))
		return TypeCroisement::Superposition;
	if (Egaux(s.a, t.a) || Egaux(s.a, t.b) || Egaux(s.b, t.a) || Egaux(s.b, t.b))
		return TypeCroisement::PosteCommun;
	const int o1 = Signe(Vectoriel(s.a, s.b, t.a));
	const int o2 = Signe(Vectoriel(s.a, s.b, t.b));
	const int o3 = Signe(Vectoriel(t.a, t.b, s.a));
	const int o4 = Signe(Vectoriel(t.a, t.b, s.b));
	if (o1 * o2 < 0 && o3 * o4 < 0)
		return TypeCroisement::Franc;
	return TypeCroisement::Contact;
}

} // namespace vr20
