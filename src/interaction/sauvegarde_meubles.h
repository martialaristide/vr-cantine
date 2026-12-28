// =============================================================================
// VR-20 : sauvegarder l'arrangement des meubles et le recharger (jalon 5).
//
// Ce qu'on enregistre : pour chaque meuble, son nom (son identifiant, jamais
// réutilisé), la position de son centre (x, z, en mètres) et ses quarts de tour.
// Ce qu'on n'enregistre pas : les dimensions et le fichier .obj, qui restent
// dans objets.txt (une seule source pour chaque information), la prise en main
// (un meuble tenu n'est pas posé) et l'aperçu du fondu.
//
// Le fichier est du texte :
//   VERSION 1
//   meuble <nom> <x_m> <z_m> <quarts>
//   FIN <nombre de meubles>
// Les décimaux sont écrits avec 9 chiffres significatifs (%.9g) : la relecture
// rend exactement le même float. Lignes vides et lignes en # ignorées.
//
// Chargement, tout ou rien (décision 7) : le fichier est lu dans une copie de la
// scène ; au moindre défaut (version inconnue, ligne illisible, meuble inconnu
// ou en double ou absent, quart de tour hors 0..3, hors de la pièce, deux meubles
// l'un dans l'autre, FIN absente ou fausse), la scène n'est pas touchée et le
// bilan dit la ligne et la raison. Calcul pur : aucune dépendance au kit.
// =============================================================================
#pragma once

#include "reamenagement.h"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace vr20 {

constexpr int kVersionMeubles = 1;

struct BilanMeubles {
        bool ok;       // l'arrangement a été appliqué à la scène
        bool absent;   // le fichier n'existe pas (premier lancement : rien d'anormal)
        int appliques; // nombre de meubles remis à leur place
        int ligne;     // ligne fautive (1 = première), 0 si aucune
        char raison[120];
};

inline void Refuser(BilanMeubles &b, int ligne, const char *raison) {
        b.ok = false;
        b.appliques = 0;
        b.ligne = ligne;
        std::snprintf(b.raison, sizeof(b.raison), "%s", raison);
}

// Écrit l'arrangement dans texte. Rend le nombre de caractères, ou -1 si texte
// est trop petit (texte reste alors vide).
inline int EcrireMeubles(const Scene &s, char *texte, int taille) {
        if (!texte || taille <= 0)
                return -1;
        texte[0] = '\0';
        int ecrits = std::snprintf(texte, (size_t)taille,
                                   "# Arrangement des meubles sauvegardé par le simulateur (VR-20).\n"
                                   "# meuble nom x_m z_m quarts_de_tour (centre du meuble, en mètres)\n"
                                   "VERSION %d\n",
                                   kVersionMeubles);
        if (ecrits < 0 || ecrits >= taille) {
                texte[0] = '\0';
                return -1;
        }
        for (int i = 0; i < s.n; ++i) {
                const Meuble &m = s.m[i];
                const int n = std::snprintf(texte + ecrits, (size_t)(taille - ecrits), "meuble %s %.9g %.9g %d\n", m.nom,
                                            (double)m.x, (double)m.z, m.quarts & 3);
                if (n < 0 || n >= taille - ecrits) {
                        texte[0] = '\0';
                        return -1;
                }
                ecrits += n;
        }
        const int n = std::snprintf(texte + ecrits, (size_t)(taille - ecrits), "FIN %d\n", s.n);
        if (n < 0 || n >= taille - ecrits) {
                texte[0] = '\0';
                return -1;
        }
        return ecrits + n;
}

// Lit texte et applique l'arrangement à s, tout ou rien. Rend b.ok.
inline bool LireMeubles(const char *texte, Scene &s, BilanMeubles &b) {
        std::memset(&b, 0, sizeof(b));
        Scene t = s; // copie de travail : s n'est modifiée qu'à la fin
        bool vu[kMaxMeubles] = {};
        bool version = false, fin = false;
        int appliques = 0, numero = 0;
        const char *p = texte;
        while (*p) {
                ++numero;
                const char *finLigne = std::strchr(p, '\n');
                const size_t len = finLigne ? (size_t)(finLigne - p) : std::strlen(p);
                char ligne[200];
                if (len >= sizeof(ligne)) {
                        Refuser(b, numero, "ligne trop longue");
                        return false;
                }
                std::memcpy(ligne, p, len);
                ligne[len] = '\0';
                p = finLigne ? finLigne + 1 : p + len;
                size_t fin2 = len; // retire \r et les espaces de fin
                while (fin2 > 0 && (ligne[fin2 - 1] == '\r' || ligne[fin2 - 1] == ' ' || ligne[fin2 - 1] == '\t'))
                        ligne[--fin2] = '\0';
                const char *c = ligne;
                while (*c == ' ' || *c == '\t')
                        ++c;
                if (*c == '\0' || *c == '#')
                        continue;
                if (fin) {
                        Refuser(b, numero, "du texte après la ligne FIN");
                        return false;
                }
                char mot[16];
                int apres = 0;
                if (std::sscanf(c, "%15s%n", mot, &apres) != 1) {
                        Refuser(b, numero, "ligne illisible");
                        return false;
                }
                const char *reste = c + apres;
                if (!version) {
                        int v = 0, pos = -1;
                        if (std::strcmp(mot, "VERSION") != 0 || std::sscanf(reste, "%d%n", &v, &pos) != 1 || reste[pos] != '\0') {
                                Refuser(b, numero, "la première ligne utile doit être VERSION <numéro>");
                                return false;
                        }
                        if (v != kVersionMeubles) {
                                char msg[120];
                                std::snprintf(msg, sizeof(msg), "version %d inconnue (ce programme lit la version %d)", v,
                                              kVersionMeubles);
                                Refuser(b, numero, msg);
                                return false;
                        }
                        version = true;
                } else if (std::strcmp(mot, "meuble") == 0) {
                        char nom[48];
                        float x = 0.f, z = 0.f;
                        int q = 0, pos = -1;
                        if (std::sscanf(reste, "%47s %f %f %d%n", nom, &x, &z, &q, &pos) != 4 || reste[pos] != '\0') {
                                Refuser(b, numero, "ligne meuble illisible ou coupée (attendu : meuble nom x z quarts)");
                                return false;
                        }
                        int k = -1;
                        for (int i = 0; i < t.n; ++i)
                                if (std::strcmp(t.m[i].nom, nom) == 0)
                                        k = i;
                        if (k < 0) {
                                char msg[120];
                                std::snprintf(msg, sizeof(msg), "meuble inconnu : %.40s", nom);
                                Refuser(b, numero, msg);
                                return false;
                        }
                        if (vu[k]) {
                                char msg[120];
                                std::snprintf(msg, sizeof(msg), "meuble en double : %.40s", nom);
                                Refuser(b, numero, msg);
                                return false;
                        }
                        if (!std::isfinite(x) || !std::isfinite(z)) {
                                Refuser(b, numero, "position qui n'est pas un nombre");
                                return false;
                        }
                        if (q < 0 || q > 3) {
                                Refuser(b, numero, "quarts de tour hors de 0 à 3");
                                return false;
                        }
                        Meuble essai = t.m[k];
                        essai.x = x;
                        essai.z = z;
                        essai.quarts = q;
                        if (!DansLaPiece(t.piece, x, z, DemiX(essai), DemiZ(essai))) {
                                Refuser(b, numero, "le meuble sort de la pièce");
                                return false;
                        }
                        t.m[k] = essai;
                        vu[k] = true;
                        ++appliques;
                } else if (std::strcmp(mot, "FIN") == 0) {
                        int n = 0, pos = -1;
                        if (std::sscanf(reste, "%d%n", &n, &pos) != 1 || reste[pos] != '\0') {
                                Refuser(b, numero, "ligne FIN illisible");
                                return false;
                        }
                        if (n != appliques) {
                                Refuser(b, numero, "la ligne FIN ne compte pas les meubles lus");
                                return false;
                        }
                        fin = true;
                } else {
                        Refuser(b, numero, "mot inconnu en début de ligne");
                        return false;
                }
        }
        if (!version) {
                Refuser(b, 0, "pas de ligne VERSION : fichier vide ou autre chose");
                return false;
        }
        if (!fin) {
                Refuser(b, numero, "pas de ligne FIN : fichier coupé");
                return false;
        }
        for (int i = 0; i < t.n; ++i)
                if (!vu[i]) {
                        char msg[120];
                        std::snprintf(msg, sizeof(msg), "meuble absent du fichier : %.40s", t.m[i].nom);
                        Refuser(b, 0, msg);
                        return false;
                }
        const float eps = 1e-4f;
        for (int i = 0; i < t.n; ++i)
                for (int j = i + 1; j < t.n; ++j) {
                        const float ex = std::fabs(t.m[i].x - t.m[j].x) - (DemiX(t.m[i]) + DemiX(t.m[j]));
                        const float ez = std::fabs(t.m[i].z - t.m[j].z) - (DemiZ(t.m[i]) + DemiZ(t.m[j]));
                        if (ex < -eps && ez < -eps) {
                                char msg[120];
                                std::snprintf(msg, sizeof(msg), "%.40s et %.40s se chevauchent", t.m[i].nom, t.m[j].nom);
                                Refuser(b, numero, msg);
                                return false;
                        }
                }
        s = t;
        b.ok = true;
        b.appliques = appliques;
        return true;
}

// Sauvegarde dans chemin : écrit chemin.tmp, puis le met à la place du fichier
// visé (l'ancien passe par .bak, car sous Windows rename échoue si la cible
// existe). Une sauvegarde coupée en route ne casse pas l'ancienne.
inline bool SauverMeubles(const char *chemin, const Scene &s, char *erreur, int tailleErreur) {
        static char texte[4096];
        const int n = EcrireMeubles(s, texte, (int)sizeof(texte));
        auto echec = [&](const char *raison) {
                if (erreur && tailleErreur > 0)
                        std::snprintf(erreur, (size_t)tailleErreur, "%s", raison);
                return false;
        };
        if (n < 0)
                return echec("arrangement trop long pour la sauvegarde");
        char tmp[512], bak[512];
        if (std::snprintf(tmp, sizeof(tmp), "%s.tmp", chemin) >= (int)sizeof(tmp) ||
            std::snprintf(bak, sizeof(bak), "%s.bak", chemin) >= (int)sizeof(bak))
                return echec("chemin trop long");
        std::FILE *f = std::fopen(tmp, "wb");
        if (!f)
                return echec("impossible d'écrire le fichier temporaire");
        const bool ecrit = std::fwrite(texte, 1, (size_t)n, f) == (size_t)n;
        const bool ferme = std::fclose(f) == 0;
        if (!ecrit || !ferme) {
                std::remove(tmp);
                return echec("écriture incomplète");
        }
        std::remove(bak);
        const bool ancien = std::rename(chemin, bak) == 0;
        if (std::rename(tmp, chemin) != 0) {
                if (ancien)
                        std::rename(bak, chemin);
                std::remove(tmp);
                return echec("impossible de remplacer le fichier");
        }
        if (ancien)
                std::remove(bak);
        return true;
}

// Lit chemin et applique l'arrangement à s. Fichier absent : b.absent = true,
// s inchangée (premier lancement). Fichier refusé : s inchangée, b dit pourquoi.
inline bool ChargerMeublesFichier(const char *chemin, Scene &s, BilanMeubles &b) {
        std::memset(&b, 0, sizeof(b));
        std::FILE *f = std::fopen(chemin, "rb");
        if (!f) {
                b.absent = true;
                std::snprintf(b.raison, sizeof(b.raison), "pas de sauvegarde");
                return false;
        }
        static char texte[8192];
        const size_t lus = std::fread(texte, 1, sizeof(texte) - 1, f);
        const bool tropGros = std::fgetc(f) != EOF;
        std::fclose(f);
        if (tropGros) {
                Refuser(b, 0, "fichier trop gros pour être une sauvegarde");
                return false;
        }
        texte[lus] = '\0';
        return LireMeubles(texte, s, b);
}

} // namespace vr20
