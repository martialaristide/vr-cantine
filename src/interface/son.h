// VR-20, jalon 3 : le son placé. Calcul pur, aucun kit nécessaire : le module audio du kit
// (NKAudio) reçoit ces valeurs dans main.cpp.
//
// Trois règles du cours :
//   1. L'auditeur est à la position de la TÊTE PLUS LE DÉCALAGE DE MONDE. Se déplacer, ce n'est pas
//      bouger la caméra : c'est ajouter un décalage au monde, et l'auditeur doit recevoir la même
//      somme. Sans elle il reste au point de départ, et rien ne le signale (exercice 8, chapitre 14).
//   2. On lui donne l'avant ET le haut de la tête, à chaque image (exercice 7).
//   3. L'occlusion se calcule avec trois rayons, pas un : un seul donne tout ou rien et le son saute
//      quand on passe derrière un meuble (exercice 10). Ici les murs de la pièce ne comptent pas,
//      seuls les meubles cachent la source.
#pragma once

#include "reamenagement.h"

namespace vr20 {

struct SourceSon {
	Vec3 position;     // dans la pièce, en mètres
	float distMin;     // distance sans atténuation : le plancher qui protège l'oreille
	float distMax;     // au-delà, silence
	float ecart;       // écart des deux rayons de côté, en mètres
};

// La position de l'oreille dans le monde : la tête que rend le casque, plus le décalage de monde.
inline Vec3 PositionAuditeur(const Vec3 &tete, float decalX, float decalZ) {
	return { tete.x + decalX, tete.y, tete.z + decalZ };
}

inline float Distance(const Vec3 &a, const Vec3 &b) {
	const float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
	return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// Le gain du modèle inverse : 1 sous distMin, min / (min + (d - min)) = min / d au-delà, 0 passé
// distMax (à distMax exactement, le son passe encore). C'est NOTRE calcul de contrôle, écrit dans
// le journal : le gain réel est celui du moteur audio.
inline float GainInverse(float dist, float distMin, float distMax) {
	if (dist < distMin) return 1.f;
	if (dist > distMax) return 0.f;
	return distMin / dist;
}

// Un segment de a vers b coupe-t-il un meuble ?
inline bool SegmentCoupeMeuble(const Scene &s, const Vec3 &a, const Vec3 &b) {
	const Vec3 d = { b.x - a.x, b.y - a.y, b.z - a.z };
	for (int i = 0; i < s.n; ++i) {
		const Meuble &m = s.m[i];
		const Vec3 mn = { m.x - DemiX(m), 0.f, m.z - DemiZ(m) };
		const Vec3 mx = { m.x + DemiX(m), m.h, m.z + DemiZ(m) };
		float t = 0.f;
		if (RayonBoite(a, d, mn, mx, t) && t <= 1.f) return true;
	}
	return false;
}

// Combien de rayons sur trois sont bloqués : vers la source, puis vers (sx + e, sy, sz) et (sx, sy, sz + e).
inline int RayonsBloques(const Scene &s, const Vec3 &auditeur, const SourceSon &son) {
	const Vec3 cibles[3] = { son.position,
							 { son.position.x + son.ecart, son.position.y, son.position.z },
							 { son.position.x, son.position.y, son.position.z + son.ecart } };
	int bloques = 0;
	for (int k = 0; k < 3; ++k) {
		if (SegmentCoupeMeuble(s, auditeur, cibles[k])) ++bloques;
	}
	return bloques;
}

// L'occlusion envoyée au moteur : 0 (rien ne cache) à 1 (trois rayons sur trois bloqués).
inline float Occlusion(int bloques) {
	return static_cast<float>(bloques) / 3.f;
}

} // namespace vr20
