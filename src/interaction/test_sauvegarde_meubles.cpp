// Test de sauvegarde_meubles.h : enregistrer, recharger, vérifier l'égalité, et
// refuser proprement les fichiers cassés (la scène reste alors intacte).
// Compiler : clang++ -std=c++17 -Wall -Wextra test_sauvegarde_meubles.cpp -o test_sauvegarde_meubles
#include "sauvegarde_meubles.h"

#include <cstdio>
#include <cstring>
#include <string>

using namespace vr20;

static int verifs = 0, echecs = 0;
#define VERIF(cond, msg) do { ++verifs; if (!(cond)) { ++echecs; std::printf("ECHEC : %s (ligne %d)\n", msg, __LINE__); } } while (0)

static void Ajouter(Scene &s, const char *nom, float l, float p, float h, float x, float z, int q) {
        Meuble &m = s.m[s.n++];
        std::memset(&m, 0, sizeof(m));
        std::snprintf(m.nom, sizeof(m.nom), "%s", nom);
        m.l = l * 0.01f; m.p = p * 0.01f; m.h = h * 0.01f;
        m.x = x * 0.01f; m.z = z * 0.01f; m.quarts = q; m.mesure = true;
}

// Le rangement de départ : les cotes et positions de src/piece/objets.txt.
static void Depart(Scene &s) {
        Vider(s, Piece{4.45f, 1.60f, 3.39f});
        Ajouter(s, "table_restaurant", 138, 59, 74, 140, -45, 0);
        Ajouter(s, "table_cuisine", 247, 60, 90, -60, -45, 0);
        Ajouter(s, "congelateur", 130, 80, 76, -150, 38, 0);
        Ajouter(s, "refrigerateur", 48, 48, 141, 190, 50, 0);
        Ajouter(s, "etagere", 138, 60, 90, 30, 48, 0);
}

static bool MemePlace(const Scene &a, const Scene &b) {
        if (a.n != b.n) return false;
        for (int i = 0; i < a.n; ++i)
                if (std::strcmp(a.m[i].nom, b.m[i].nom) != 0 || a.m[i].x != b.m[i].x || a.m[i].z != b.m[i].z ||
                    a.m[i].quarts != b.m[i].quarts)
                        return false;
        return true;
}

// Charge texte dans une scène de départ ; rend le bilan, et dit si la scène a changé.
static BilanMeubles Essai(const char *texte, bool *intacte) {
        Scene s, ref;
        Depart(s);
        Depart(ref);
        BilanMeubles b;
        LireMeubles(texte, s, b);
        if (intacte) *intacte = MemePlace(s, ref);
        return b;
}

static void Refus(const char *nom, const std::string &texte, int ligne, const char *morceau) {
        bool intacte = false;
        const BilanMeubles b = Essai(texte.c_str(), &intacte);
        char m[160];
        std::snprintf(m, sizeof(m), "%s : refusé", nom);
        VERIF(!b.ok, m);
        std::snprintf(m, sizeof(m), "%s : scène intacte", nom);
        VERIF(intacte, m);
        std::snprintf(m, sizeof(m), "%s : ligne %d (reçu %d)", nom, ligne, b.ligne);
        VERIF(b.ligne == ligne, m);
        std::snprintf(m, sizeof(m), "%s : raison contient « %s » (reçu « %s »)", nom, morceau, b.raison);
        VERIF(std::strstr(b.raison, morceau) != nullptr, m);
}

int main() {
        // --- 1. Aller-retour en mémoire, avec des positions déplacées et des décimaux qui ne tombent pas juste
        Scene a, b;
        Depart(a);
        a.m[0].x = 1.3f; a.m[0].z = -0.1f; a.m[0].quarts = 1; // table_restaurant tournée : 59 en x, 138 en z
        a.m[1].x = -0.623456789f;                        // table_cuisine
        a.m[2].x = -1.4123457f;                          // congelateur
        a.m[3].z = 0.4f;                                 // refrigerateur
        a.m[4].x = 0.2987654f;                           // etagere
        static char texte[4096];
        const int n = EcrireMeubles(a, texte, (int)sizeof(texte));
        VERIF(n > 0, "écriture en mémoire");
        VERIF((int)std::strlen(texte) == n, "longueur rendue = longueur écrite");
        Depart(b);
        BilanMeubles bil;
        VERIF(LireMeubles(texte, b, bil), "relecture acceptée");
        VERIF(bil.ok && bil.appliques == 5, "5 meubles remis en place");
        VERIF(MemePlace(a, b), "même arrangement après relecture (égalité exacte des float)");
        VERIF(b.m[1].x == -0.623456789f && b.m[0].quarts == 1, "0,623456789 et le quart de tour reviennent identiques");
        VERIF(b.m[0].l == a.m[0].l && b.m[0].mesure, "dimensions et mesure restent celles de objets.txt");

        // --- 2. Six chiffres ne suffisent pas : la preuve qu'il en faut neuf
        char court[32];
        std::snprintf(court, sizeof(court), "%.6g", (double)a.m[1].x);
        float f6 = 0.f;
        std::sscanf(court, "%f", &f6);
        VERIF(f6 != a.m[1].x, "avec %.6g, la valeur ne reviendrait pas identique");

        // --- 3. Aller-retour par fichier, deux sauvegardes de suite, sans reste
        const char *chemin = "essai_arrangement.txt";
        char erreur[160] = "";
        std::remove(chemin);
        VERIF(SauverMeubles(chemin, a, erreur, (int)sizeof(erreur)), "sauvegarde 1");
        a.m[3].z = 0.3f;
        VERIF(SauverMeubles(chemin, a, erreur, (int)sizeof(erreur)), "sauvegarde 2 par-dessus la première");
        Depart(b);
        VERIF(ChargerMeublesFichier(chemin, b, bil) && MemePlace(a, b), "fichier relu = dernier arrangement");
        std::FILE *reste = std::fopen("essai_arrangement.txt.tmp", "rb");
        VERIF(reste == nullptr, "pas de .tmp qui traîne");
        if (reste) std::fclose(reste);
        reste = std::fopen("essai_arrangement.txt.bak", "rb");
        VERIF(reste == nullptr, "pas de .bak qui traîne");
        if (reste) std::fclose(reste);
        std::remove(chemin);
        Depart(b);
        VERIF(!ChargerMeublesFichier(chemin, b, bil) && bil.absent, "fichier absent : signalé, pas une erreur");
        Scene ref; Depart(ref);
        VERIF(MemePlace(b, ref), "fichier absent : la scène de départ reste");
        VERIF(!SauverMeubles("dossier_qui_n_existe_pas/x.txt", a, erreur, (int)sizeof(erreur)) && erreur[0],
              "sauvegarde dans un dossier absent : refusée avec une raison");

        // --- 4. Le départ lui-même passe (les cinq meubles de objets.txt ne se chevauchent pas)
        Depart(a);
        EcrireMeubles(a, texte, (int)sizeof(texte));
        bool intacte = false;
        VERIF(Essai(texte, &intacte).ok, "le rangement de départ est un arrangement valide");

        // --- 5. Fichiers cassés : refus entier, ligne et raison
        const std::string tete = "VERSION 1\n";
        const std::string tout =
            "meuble table_restaurant 1.4 -0.45 0\nmeuble table_cuisine -0.6 -0.45 0\nmeuble congelateur -1.5 0.38 0\n"
            "meuble refrigerateur 1.9 0.5 0\nmeuble etagere 0.3 0.48 0\n";
        VERIF(Essai((tete + tout + "FIN 5\n").c_str(), &intacte).ok, "fichier écrit à la main, correct : accepté");
        Refus("vide", "", 0, "VERSION");
        Refus("sans version", tout + "FIN 5\n", 1, "VERSION");
        Refus("version 2", "VERSION 2\n" + tout + "FIN 5\n", 1, "version 2");
        Refus("sans FIN (coupé)", tete + tout, 6, "FIN");
        Refus("coupé au milieu d'une ligne", tete + "meuble table_restaurant 1.4 -0.4", 2, "coupée");
        Refus("FIN fausse", tete + tout + "FIN 4\n", 7, "FIN");
        Refus("meuble inconnu", tete + "meuble piano 0 0 0\n", 2, "inconnu");
        Refus("meuble en double", tete + "meuble etagere 0.3 0.48 0\nmeuble etagere 0.3 0.48 0\n", 3, "double");
        Refus("quarts hors plage", tete + "meuble etagere 0.3 0.48 5\n", 2, "quarts");
        Refus("quarts texte", tete + "meuble etagere 0.3 0.48 un\n", 2, "illisible");
        Refus("reste en fin de ligne", tete + "meuble etagere 0.3 0.48 0 truc\n", 2, "illisible");
        Refus("position NaN", tete + "meuble etagere nan 0.48 0\n", 2, "nombre");
        Refus("hors de la pièce", tete + "meuble etagere 5 0.48 0\n", 2, "sort de la pièce");
        Refus("mot inconnu", tete + "armoire etagere 0.3 0.48 0\n", 2, "mot inconnu");
        Refus("texte après FIN", tete + tout + "FIN 5\nmeuble etagere 0 0 0\n", 8, "après");
        {
                // un meuble manque : l'arrangement serait incomplet
                std::string sans = tete + "meuble table_restaurant 1.4 -0.45 0\nFIN 1\n";
                Refus("meubles absents", sans, 0, "absent");
        }
        {
                // deux meubles l'un dans l'autre : table_cuisine posée sur l'étagère
                std::string coll = tete +
                    "meuble table_restaurant 1.4 -0.45 0\nmeuble table_cuisine 0.3 0.48 0\nmeuble congelateur -1.5 0.38 0\n"
                    "meuble refrigerateur 1.9 0.5 0\nmeuble etagere 0.3 0.48 0\nFIN 5\n";
                Refus("chevauchement", coll, 7, "chevauchent");
        }

        // --- 6. Retours à la ligne Windows, commentaires, lignes vides
        {
                std::string w = "# commentaire\r\n\r\nVERSION 1\r\n";
                for (const char *c = tout.c_str(); *c; ++c) { if (*c == '\n') w += "\r\n"; else w += *c; }
                w += "FIN 5\r\n";
                VERIF(Essai(w.c_str(), &intacte).ok, "fin de ligne \\r\\n et commentaires acceptés");
        }

        std::printf("%d verifications, %d echec(s)\n", verifs, echecs);
        return echecs == 0 ? 0 : 1;
}
