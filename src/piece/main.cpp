// =============================================================================
// VR-20 : la cuisine d'une cantine et la marche en avant (jalon 1).
//
// Programme DÉRIVÉ de NKXRDemo (kit Nkentseu / NKXR, Rihen Universe). La boucle
// XR, la stéréo simulée (deux yeux, souris = tête) et les crochets d'agent sont
// ceux de la démo, laissés tels quels. Ce qui change :
//   - la scène est une PIÈCE VIDE rectangulaire à l'échelle (sol + quatre murs),
//     en mètres, STAGE : y = 0 au sol, la tête démarre au centre de la pièce ;
//   - les dimensions se règlent par l'environnement, en CENTIMÈTRES :
//       VR20_LONGUEUR_CM (axe x), VR20_LARGEUR_CM (axe z), VR20_HAUTEUR_CM (axe y) ;
//   - SANS ces trois variables, les dimensions sont des valeurs de SUBSTITUTION
//     (600 x 400 x 280 cm) : ce ne sont PAS des mesures de la cantine, le
//     programme l'écrit dans la fenêtre et dans le journal ;
//   - le temps d'image est mesuré (intervalle entre deux images et travail de
//     l'image) et écrit dans temps_image.txt à la fermeture.
// Jalon 2 : on réaménage la pièce.
//   - cinq meubles lus dans objets.txt, chacun chargé depuis son fichier .obj
//     (dossier désigné par VR20_DONNEES) ;
//   - clic droit maintenu = saisir le meuble visé et le déplacer ; R = un quart de
//     tour ; relâcher = poser. Un meuble ne traverse ni un mur ni un autre meuble ;
//   - déplacement par TÉLÉPORTATION (clic gauche sur le sol visé), avec un fondu au
//     noir : voir DECISIONS.md, décision 3. VR20_DEPLACEMENT=continu rend les flèches
//     au déplacement continu de la démo.
// Jalon 3 : un panneau lisible et un son placé.
//   - un panneau sur le mur du fond, dans la SCÈNE (pavés posés sur le mur, donc cachés par
//     les meubles et vus en perspective par chaque œil). Son texte vient de panneau.txt
//     (quatre lignes, cent caractères au plus). La hauteur des lettres est CALCULÉE : elle couvre
//     au moins 20 pixels de la place la plus lointaine, avec la vraie résolution de l'œil
//     (panneau.h, exercices 1 et 2 du chapitre 14) ;
//   - un son placé (NKAudio) au four : l'auditeur est à la tête PLUS le décalage de la
//     téléportation, avec l'avant et le haut de la tête, et une occlusion à trois rayons quand un
//     meuble cache la source (son.h, exercices 7, 8 et 10).
// Reste de l'en-tête d'origine ci-dessous.
// =============================================================================
// =============================================================================
// NKXRDemo — Étage 0 : une scène NKRenderer rendue en STÉRÉO SIMULÉE via NKXR.
//
// Ce que cette démo prouve (et rien de plus — étage 0 assumé) :
//   - le cycle de vie XR complet (événements READY→FOCUSED, STOPPING→End) ;
//   - la boucle de frame OpenXR-style (WaitFrame → BeginFrame → LocateViews
//     au predictedDisplayTime → rendu par œil → EndFrame avec couche) ;
//   - deux yeux séparés d'un IPD réel, souris = tête, ZQSD/WASD = déplacement ;
//   - les entrées par ACTIONS (clic gauche = « sélectionner » teinte le cube).
//
// Architecture rendu (patron éprouvé NK3DModeler/NkAnimaEditor — AUCUNE passe
// de NKRenderer modifiée, c'est la contrainte de l'étage 0) :
//   rMain (For2D)   : possède la frame — BeginFrame/Present/EndFrame, compose
//                     les deux yeux côte à côte via Render2D::DrawImage ;
//   rEye[2] (ForGame): un renderer par œil, MÊME device, rendu offscreen en
//                     mode partagé — jamais BeginFrame, on rejoue à la main
//                     FlushGraphRebuilds + ResetFrame + Upload (piège n°8 du
//                     modeleur), puis graph->Execute(cmd) AVANT le Present du
//                     compositeur (passes imbriquées interdites sous Vulkan).
//   Un renderer par œil parce que SetFinalColorTarget/SetRenderSizeOverride
//   RECONSTRUISENT le render graph : basculer une cible par frame est banni.
//
// Crochets d'agent (captures déterministes, cf. boucle du modeleur) :
//   NK_XR_SIM_POSE="yaw,pitch,x,y,z"  fige la tête (module NKXR)
//   NK_XR_SHOT=<frame>                capture les deux yeux en PNG à la frame
//   NK_XR_SHOT_PREFIX=<prefixe>       défaut "nkxr" -> nkxr_L.png / nkxr_R.png
//   NK_XR_EXIT=<frame>                sortie propre (par RequestExit → End)
//   L'animation est cadencée sur l'INDEX de frame, pas l'horloge murale :
//   même frame => même image, le diff pixel a un sens.
// =============================================================================
#include "NKPlatform/NkPlatformDetect.h"
#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKTime/NkTime.h"
#include "NKLogger/NkLog.h"

#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRHI/Vulkan/NkVulkanDevice.h" // liaison OpenXR : handles Vulkan natifs
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Core/NkCamera.h"
#include "NKRenderer/Core/NkRenderGraph.h"
#include "NKRenderer/Core/NkTextureLibrary.h"
#include "NKRenderer/Materials/NkMaterialCollection.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Offscreen/NkOffscreenTarget.h"
#include "NKRenderer/Tools/Shadow/NkVirtualShadowMaps.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKRenderer/Tools/Render2D/NkRender2D.h"
#include "NKRenderer/Tools/Overlay/NkOverlayRenderer.h"

#include "NKXR/NKXR.h"

// Jalon 2 : saisir, poser et se téléporter (calcul pur, copié à côté de ce fichier).
#include "reamenagement.h"
#include "panneau.h" // jalon 3 : le panneau lisible dans la scène
#include "son.h"     // jalon 3 : le son placé (calculs purs)
#include "annonce.h" // jalon 4 : le panneau annonce le premier croisement (inclut circuits.h et croisements.h)
#include "sauvegarde_meubles.h"
#if defined(_WIN32)
#include <direct.h>
#else
#include <sys/stat.h>
#endif
#include "NKAudio/NkAudio.h"

#include <cstdlib>
#include <cstdio>  // snprintf : chemins des captures d'agent, comme le modeleur
#include <cstring> // strcmp : sélection de backend NK_XR_BACKEND
#include <algorithm> // std::sort : médiane du temps d'image

// Win32 définit DrawText en macro (GDI) — collision avec NkOverlayRenderer::DrawText.
#ifdef DrawText
#undef DrawText
#endif

using namespace nkentseu;
using namespace nkentseu::renderer;
namespace nkxr = nkentseu::xr;

static void ConfigureAppData(NkAppData &d) {
	d.appName = "NKXRDemo";
}
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

namespace {

	// Dimensions de la pièce, en MÈTRES (axe x = longueur, z = largeur, y = hauteur).
	struct RoomDims {
		float32 length;
		float32 width;
		float32 height;
		bool provisional; // vrai : valeurs de substitution, pas des mesures
	};

	// Un parallélépipède plein, posé par son centre et ses tailles. Le cube
	// unitaire du MeshSystem a une demi-étendue de 0,5 : une échelle S donne un
	// côté S.
	void SubmitBox(NkRender3D *r3d, NkMeshSystem *meshes, const NkVec3f &center, const NkVec3f &size,
				   const NkVec3f &tint) {
		NkDrawCall3D dc;
		dc.mesh = meshes->GetCube();
		dc.transform = NkMat4f::Translate(center) * NkMat4f::Scale(size);
		dc.aabb = { { center.x - size.x * 0.5f, center.y - size.y * 0.5f, center.z - size.z * 0.5f },
					{ center.x + size.x * 0.5f, center.y + size.y * 0.5f, center.z + size.z * 0.5f } };
		dc.castShadow = false;
		dc.tint = tint;
		dc.metallic = 0.f;
		dc.roughness = 0.9f;
		r3d->Submit(dc);
	}

	// La pièce vide, soumise à l'IDENTIQUE aux deux yeux : la stéréo vient des
	// caméras, jamais du contenu. Les faces INTÉRIEURES des murs sont à
	// +-length/2 et +-width/2 : l'intérieur mesure exactement length x width.
	// Les couleurs des murs ne servent qu'à s'orienter (et à juger la parallaxe).
	void SubmitRoom(NkRender3D *r3d, NkMeshSystem *meshes, const RoomDims &room) {
		const float32 t = 0.10f; // épaisseur des murs (rendu seulement)
		const float32 hl = room.length * 0.5f;
		const float32 hw = room.width * 0.5f;
		const float32 hh = room.height * 0.5f;
		// sol : dessus à y = 0
		SubmitBox(r3d, meshes, { 0.f, -0.01f, 0.f }, { room.length + 2.f * t, 0.02f, room.width + 2.f * t },
				  { 0.55f, 0.52f, 0.48f });
		// mur devant (z négatif) : l'avant de la tête au départ
		SubmitBox(r3d, meshes, { 0.f, hh, -hw - t * 0.5f }, { room.length + 2.f * t, room.height, t },
				  { 0.85f, 0.70f, 0.55f });
		// mur derrière (z positif)
		SubmitBox(r3d, meshes, { 0.f, hh, hw + t * 0.5f }, { room.length + 2.f * t, room.height, t },
				  { 0.60f, 0.70f, 0.85f });
		// mur à droite (x positif)
		SubmitBox(r3d, meshes, { hl + t * 0.5f, hh, 0.f }, { t, room.height, room.width },
				  { 0.65f, 0.80f, 0.62f });
		// mur à gauche (x négatif)
		SubmitBox(r3d, meshes, { -hl - t * 0.5f, hh, 0.f }, { t, room.height, room.width },
				  { 0.85f, 0.62f, 0.62f });
		// plafond : dessous à y = height
		SubmitBox(r3d, meshes, { 0.f, room.height + t * 0.5f, 0.f }, { room.length + 2.f * t, t, room.width + 2.f * t },
				  { 0.90f, 0.90f, 0.88f });
		// mètre virtuel : 1,00 m en dix segments de 10 cm (rouge / blanc), pour juger
		// l'échelle à l'oeil. Un au sol, un debout contre le mur du fond.
		for (int i = 0; i < 10; ++i) {
			const float32 d = 0.05f + 0.10f * float32(i);
			const NkVec3f tintM = (i % 2 == 0) ? NkVec3f{ 0.90f, 0.10f, 0.10f } : NkVec3f{ 0.95f, 0.95f, 0.95f };
			SubmitBox(r3d, meshes, { -0.50f + d, 0.02f, -hw + 0.60f }, { 0.10f, 0.02f, 0.05f }, tintM);
			SubmitBox(r3d, meshes, { 0.f, d, -hw + 0.03f }, { 0.05f, 0.10f, 0.05f }, tintM);
		}
	}

	// Caméra NKRenderer depuis une vue XR (pose + FOV, symétrique ou non).
	// viewerOffset = position du SPECTATEUR dans le monde (locomotion stick) :
	// ajoutée aux poses trackées, jamais écrite dedans.
	NkCamera3D CameraFromXrView(const nkxr::NkXrView &view, const math::NkVec3f &viewerOffset) {
		NkCamera3DData cd;
		cd.position = view.position + viewerOffset;
		cd.target = cd.position + nkxr::NkXrForward(view.orientation);
		cd.up = nkxr::NkXrUp(view.orientation);
		cd.fovY = (view.fov.angleUp - view.fov.angleDown) * 180.f / math::NK_PI_F;
		const float32 tanW = math::NkTan(view.fov.angleRight) - math::NkTan(view.fov.angleLeft);
		const float32 tanH = math::NkTan(view.fov.angleUp) - math::NkTan(view.fov.angleDown);
		cd.aspect = (tanH > 1e-6f) ? (tanW / tanH) : 1.f;
		cd.nearPlane = 0.05f;
		cd.farPlane = 200.f;
		// Étage 1 : le FOV asymétrique du runtime est consommé TEL QUEL
		// (note de coordination dans la ROADMAP NKRenderer). fovY/aspect
		// restent remplis avec l'équivalent symétrique englobant pour les
		// consommateurs qui ne connaissent que l'ancien contrat.
		cd.useFovAsym = true;
		cd.fovLeft = view.fov.angleLeft;
		cd.fovRight = view.fov.angleRight;
		cd.fovUp = view.fov.angleUp;
		cd.fovDown = view.fov.angleDown;
		return NkCamera3D(cd);
	}

	uint64 EnvU64(const char *name, uint64 fallback) {
		const char *text = getenv(name);
		if (text == nullptr || *text == '\0') {
			return fallback;
		}
		return uint64(atoll(text));
	}

	float32 EnvF32(const char *name, float32 fallback) {
		const char *text = getenv(name);
		if (text == nullptr || *text == '\0') {
			return fallback;
		}
		return float32(atof(text));
	}

	// Découpe EN PLACE une liste d'extensions « séparées par espaces » (le
	// format des fonctions xrGetVulkan*ExtensionsKHR) : les espaces deviennent
	// des fins de chaîne, les pointeurs restent dans le buffer d'origine.
	uint32 SplitExtensionList(char *list, const char **out, uint32 cap) {
		uint32 count = 0;
		char *cursor = list;
		while (*cursor != '\0' && count < cap) {
			while (*cursor == ' ') {
				++cursor;
			}
			if (*cursor == '\0') {
				break;
			}
			out[count] = cursor;
			++count;
			while (*cursor != '\0' && *cursor != ' ') {
				++cursor;
			}
			if (*cursor == ' ') {
				*cursor = '\0';
				++cursor;
			}
		}
		return count;
	}

	// Statistiques d'une série de durées en ms. Médiane = valeur d'indice
	// (n-1)/2 de la série triée (la médiane basse quand n est pair).
	struct TimeStats {
		double mean;
		double median;
		double minValue;
		double maxValue;
	};

	TimeStats ComputeStats(double *values, uint32 n) {
		std::sort(values, values + n);
		double sum = 0.0;
		for (uint32 i = 0; i < n; ++i) {
			sum += values[i];
		}
		TimeStats st;
		st.mean = sum / double(n);
		st.median = values[(n - 1u) / 2u];
		st.minValue = values[0];
		st.maxValue = values[n - 1u];
		return st;
	}

	// Crochet NkVulkanDesc.pickPhysicalDevice : le runtime OpenXR répond,
	// NKRHI obéit. user = la session XR.
	void *NkXrPickPhysicalDevice(void *vkInstance, void *user) {
		return static_cast<nkxr::NkXrSession *>(user)->GetVulkanPhysicalDevice(vkInstance);
	}

} // namespace

int nkmain(const NkEntryState &state) {
	(void)state;

	const uint64 shotFrame = EnvU64("NK_XR_SHOT", 0u);
	const uint64 exitFrame = EnvU64("NK_XR_EXIT", 0u);
	const char *shotPrefixEnv = getenv("NK_XR_SHOT_PREFIX");
	const char *shotPrefix = (shotPrefixEnv && *shotPrefixEnv) ? shotPrefixEnv : "nkxr";

	// Pièce : cm dans l'environnement, mètres dans le programme. Sans les trois
	// variables, valeurs de SUBSTITUTION (pas des mesures) : le dire partout.
	const bool roomGiven = (getenv("VR20_LONGUEUR_CM") != nullptr && getenv("VR20_LARGEUR_CM") != nullptr &&
							getenv("VR20_HAUTEUR_CM") != nullptr);
	RoomDims room;
	room.length = EnvF32("VR20_LONGUEUR_CM", 600.f) * 0.01f;
	room.width = EnvF32("VR20_LARGEUR_CM", 400.f) * 0.01f;
	room.height = EnvF32("VR20_HAUTEUR_CM", 280.f) * 0.01f;
	room.provisional = !roomGiven;
	logger.Infof("[VR20] Piece %.2f x %.2f x %.2f m (%s)\n", room.length, room.width, room.height,
				 room.provisional ? "SUBSTITUTION, PAS DES MESURES" : "cotes fournies");

	// Jalon 2 : les meubles. objets.txt et le dossier objets/ sont dans VR20_DONNEES
	// (par exemple le dossier src/piece du dépôt).
	const char *donneesEnv = getenv("VR20_DONNEES");
	const char *donnees = (donneesEnv != nullptr && *donneesEnv != '\0') ? donneesEnv : ".";
	vr20::Scene scene;
	vr20::Vider(scene, { room.length, room.width, room.height });
	{
		char objetsTxt[512];
		snprintf(objetsTxt, sizeof(objetsTxt), "%s/objets.txt", donnees);
		const int lus = vr20::ChargerObjets(objetsTxt, scene);
		logger.Infof("[VR20] %d meuble(s) lus dans %s\n", lus, objetsTxt);
		for (int i = 0; i < scene.n; ++i) {
			const vr20::Meuble &m = scene.m[i];
			logger.Infof("[VR20]   %s : %.2f x %.2f x %.2f m (%s) en x=%.2f z=%.2f%s\n", m.nom, m.l, m.p, m.h,
						 m.mesure ? "cotes mesurees" : "DIMENSIONS DE SUBSTITUTION", m.x, m.z,
						 vr20::Libre(scene, i, m.x, m.z, m.quarts) ? "" : " [HORS DE LA PIECE OU EN COLLISION]");
		}
	}
	// Jalon 5 : l'arrangement des meubles se garde et se recharge (decision 7). Dossier :
	// VR20_SAUVEGARDE, sinon %LOCALAPPDATA%/VRCantine ; VR20_SAUVEGARDE=non : ni lecture ni ecriture.
	static char cheminArrangement[600] = "";
	{
	        const char *dossierEnv = getenv("VR20_SAUVEGARDE");
	        char dossier[500] = "";
	        if (dossierEnv != nullptr && strcmp(dossierEnv, "non") == 0) {
	                logger.Infof("[VR20] Arrangement : sauvegarde desactivee (VR20_SAUVEGARDE=non).\n");
	        }
	        else {
	                if (dossierEnv != nullptr && *dossierEnv != '\0') {
	                        snprintf(dossier, sizeof(dossier), "%s", dossierEnv);
	                }
	                else {
	                        const char *la = getenv("LOCALAPPDATA");
	                        const char *home = getenv("HOME");
	                        if (la != nullptr && *la != '\0') snprintf(dossier, sizeof(dossier), "%s/VRCantine", la);
	                        else if (home != nullptr && *home != '\0') snprintf(dossier, sizeof(dossier), "%s/.vrcantine", home);
	                }
	                if (dossier[0] != '\0') {
	#if defined(_WIN32)
	                        _mkdir(dossier);
	#else
	                        mkdir(dossier, 0755);
	#endif
	                        snprintf(cheminArrangement, sizeof(cheminArrangement), "%s/arrangement.txt", dossier);
	                        vr20::BilanMeubles bm;
	                        if (vr20::ChargerMeublesFichier(cheminArrangement, scene, bm)) {
	                                logger.Infof("[VR20] Arrangement recharge : %d meuble(s) remis en place (%s)\n", bm.appliques, cheminArrangement);
	                                for (int i = 0; i < scene.n; ++i) {
	                                        logger.Infof("[VR20] Arrangement   %s en x=%.3f z=%.3f quarts=%d\n", scene.m[i].nom, scene.m[i].x, scene.m[i].z, scene.m[i].quarts);
	                                }
	                        }
	                        else if (bm.absent) {
	                                logger.Infof("[VR20] Arrangement : pas de sauvegarde (%s), depart de objets.txt.\n", cheminArrangement);
	                        }
	                        else {
	                                logger.Warnf("[VR20] Arrangement : sauvegarde REFUSEE, ligne %d : %s. Depart de objets.txt.\n", bm.ligne, bm.raison);
	                        }
	                }
	                else {
	                        logger.Warnf("[VR20] Arrangement : aucun dossier de sauvegarde trouve (ni VR20_SAUVEGARDE, ni LOCALAPPDATA, ni HOME).\n");
	                }
	        }
	}
	// Jalon 3 : le texte du panneau (panneau.txt, dans le dossier des données).
	static vr20::Panneau panneau; // grand tableau de pavés : pas sur la pile
	bool panneauPret = false;
	{
		char panneauTxt[512];
		snprintf(panneauTxt, sizeof(panneauTxt), "%s/panneau.txt", donnees);
		bool coupe = false;
		const int car = vr20::ChargerTexte(panneauTxt, panneau, &coupe);
		if (car < 0) {
			logger.Warnf("[VR20] panneau.txt introuvable (%s) : texte par defaut.\n", panneauTxt);
			snprintf(panneau.lignes[0], sizeof(panneau.lignes[0]), "SAISIR : CLIC DROIT");
			snprintf(panneau.lignes[1], sizeof(panneau.lignes[1]), "TOURNER : TOUCHE R");
			snprintf(panneau.lignes[2], sizeof(panneau.lignes[2]), "ALLER : CLIC GAUCHE");
			panneau.nLignes = 3;
		}
		else {
			logger.Infof("[VR20] Panneau : %d ligne(s), %d caractere(s) dans %s%s\n", panneau.nLignes, car, panneauTxt,
						 coupe ? " (TEXTE COUPE : 4 lignes de 40 et 100 caracteres au plus)" : "");
		}
	}
	// Jalon 4 : les circuits (circuits.txt, dans le dossier des données) et l'annonce du premier
	// croisement sur le panneau. VR20_PANNEAU=consignes garde le texte de panneau.txt.
	char hudCroisement[200];
	snprintf(hudCroisement, sizeof(hudCroisement), "croisements : circuits.txt non lu");
	{
		static vr20::Circuit propre, sale; // tableaux de postes : pas sur la pile
		char circuitsTxt[512];
		char erreurCircuits[160];
		snprintf(circuitsTxt, sizeof(circuitsTxt), "%s/circuits.txt", donnees);
		const char *panneauEnv = getenv("VR20_PANNEAU");
		const bool garderConsignes = (panneauEnv != nullptr && strcmp(panneauEnv, "consignes") == 0);
		bool circuitsLus = vr20::ChargerCircuits(circuitsTxt, propre, sale, erreurCircuits, (int)sizeof(erreurCircuits));
		if (!circuitsLus) {
			// Dans le dépôt, circuits.txt est dans src/interaction, à côté de src/piece.
			snprintf(circuitsTxt, sizeof(circuitsTxt), "%s/../interaction/circuits.txt", donnees);
			circuitsLus = vr20::ChargerCircuits(circuitsTxt, propre, sale, erreurCircuits, (int)sizeof(erreurCircuits));
		}
		if (!circuitsLus) {
			logger.Warnf("[VR20] Circuits : %s non lu (%s) : le panneau garde ses consignes.\n", circuitsTxt, erreurCircuits);
		}
		else {
			vr20::Croisement trouves[16];
			const int n = vr20::TrouverCroisements(propre, sale, trouves, 16);
			const bool mesure = vr20::ToutMesure(propre) && vr20::ToutMesure(sale);
			logger.Infof("[VR20] Circuits : %d poste(s) propres, %d sale(s), %s\n", propre.n, sale.n,
						 mesure ? "positions mesurees" : "POSITIONS DE SUBSTITUTION, PAS DES MESURES (resultat provisoire)");
			if (n < 0) {
				logger.Infof("[VR20] Croisements : non calcules, un poste n'a pas de position\n");
				snprintf(hudCroisement, sizeof(hudCroisement), "croisements : non calcules (poste sans position)");
			}
			for (int i = 0; i < n && i < 16; ++i) {
				char phrase[200];
				vr20::DecrireCroisement(propre, sale, trouves[i], phrase, (int)sizeof(phrase));
				logger.Infof("[VR20] Croisement %d/%d : %s\n", i + 1, n, phrase);
				if (i == 0) snprintf(hudCroisement, sizeof(hudCroisement), "croisement 1/%d : %s%s", n, phrase, mesure ? "" : " (positions estimees)");
			}
			if (n == 0) snprintf(hudCroisement, sizeof(hudCroisement), "croisements : aucun%s", mesure ? "" : " (positions estimees)");
			if (!garderConsignes) {
				const vr20::Annonce annonce = vr20::AnnoncerCroisement(propre, sale, n, trouves[0]);
				for (int i = 0; i < annonce.nLignes && i < vr20::kLignesMax; ++i)
					snprintf(panneau.lignes[i], sizeof(panneau.lignes[i]), "%s", annonce.lignes[i]);
				panneau.nLignes = annonce.nLignes;
				for (int i = 0; i < panneau.nLignes; ++i)
					logger.Infof("[VR20] Panneau, ligne %d : %s\n", i + 1, panneau.lignes[i]);
			}
		}
	}
	const char *deplacementEnv = getenv("VR20_DEPLACEMENT");
	const bool modeContinu = (deplacementEnv != nullptr && strcmp(deplacementEnv, "continu") == 0);
	logger.Infof("[VR20] Deplacement : %s\n", modeContinu ? "CONTINU (fleches)" : "TELEPORTATION (clic gauche) avec fondu");
	vr20::Fondu fondu;
	memset(&fondu, 0, sizeof(fondu));
	NkMeshHandle meubleMesh[nkxr::NK_XR_EYE_COUNT][vr20::kMaxMeubles];

	// Jalon 3 : le son placé. La source est au four : au centre de la table de cuisine si elle existe,
	// sinon au milieu de la pièce. Un son synthétique (voir CREDITS.md), pas un enregistrement.
	vr20::SourceSon sonSource = { { 0.f, 1.0f, 0.f }, 1.0f, 20.0f, 0.3f };
	for (int i = 0; i < scene.n; ++i) {
		if (strcmp(scene.m[i].nom, "table_cuisine") == 0) {
			sonSource.position = { scene.m[i].x, 1.0f, scene.m[i].z };
		}
	}
	audio::AudioEngine &moteurSon = audio::AudioEngine::Instance();
	audio::AudioHandle voixSon;
	bool sonOk = false;
	{
		audio::AudioEngineConfig cfgSon;
		sonOk = moteurSon.Initialize(cfgSon);
		if (sonOk) {
			audio::VoiceParams vp;
			vp.volume = 0.6f;
			vp.looping = true;
			vp.source3d.positional = true;
			vp.source3d.position[0] = sonSource.position.x;
			vp.source3d.position[1] = sonSource.position.y;
			vp.source3d.position[2] = sonSource.position.z;
			vp.source3d.minDistance = sonSource.distMin; // le plancher d'un metre protege l'oreille
			vp.source3d.maxDistance = sonSource.distMax;
			vp.source3d.rolloffFactor = 1.f;
			vp.source3d.useDoppler = false;
			const int32 tauxSon = cfgSon.sampleRate;
			voixSon = moteurSon.PlayProcedural(
				[tauxSon](float32 *tampon, int32 images, int32 canaux) {
					// Un ronflement grave (110 et 165 Hz), un souffle leger, et un tic aigu toutes les 2 secondes.
					static uint64 n = 0;
					static uint32 bruit = 12345u;
					const float32 deuxPi = 6.2831853f;
					const uint64 periode = uint64(tauxSon) * 2u;
					for (int32 i = 0; i < images; ++i, ++n) {
						const float32 t = float32(n % periode) / float32(tauxSon);
						bruit = bruit * 1664525u + 1013904223u;
						const float32 souffle = (float32((bruit >> 9) & 0xFFFFu) / 32768.f - 1.f) * 0.03f;
						float32 v = 0.16f * std::sin(deuxPi * 110.f * t) + 0.09f * std::sin(deuxPi * 165.f * t) + souffle;
						if (t < 0.06f) {
							v += 0.22f * std::sin(deuxPi * 1200.f * t) * (1.f - t / 0.06f);
						}
						for (int32 c = 0; c < canaux; ++c) {
							tampon[i * canaux + c] = v;
						}
					}
				},
				vp);
			sonOk = voixSon.IsValid();
		}
	}
	if (sonOk) {
		logger.Infof("[VR20] Son : source au four en x=%.2f y=%.2f z=%.2f m, distance min %.1f m, max %.0f m\n",
					 sonSource.position.x, sonSource.position.y, sonSource.position.z, sonSource.distMin, sonSource.distMax);
	}
	else {
		logger.Warn("[VR20] Son INDISPONIBLE (moteur audio non initialise ou voix refusee) : le jalon continue sans son.");
	}
	int sonDernierB3 = -1;
	float sonDerniereDistance = -100.f;
	int sonB3Courant = 0;
	float sonDistCourante = 0.f;
	float panneauPpd = 0.f;
	float panneauDmax = 0.f;
	float panneauDist = 0.f;
	float panneauPixels = 0.f;
	vr20::Poste panneauPoste = vr20::Poste::Vu;

	// ── 1) Fenêtre ────────────────────────────────────────────────────────────
	NkWindowConfig winCfg;
	winCfg.title = "VR-20 — pièce vide à l'échelle, simulateur stéréo (souris = tête, ZQSD/WASD, Échap = quitter)";
	winCfg.width = 1280;
	winCfg.height = 720;
	winCfg.centered = true;
	winCfg.resizable = true;

	NkWindow window(winCfg);
	if (!window.IsValid()) {
		logger.Error("[NKXRDemo] Création fenêtre KO");
		return 1;
	}

	// ── 2) Session XR D'ABORD, device ENSUITE ─────────────────────────────────
	// L'ordre est dicté par OpenXR : le runtime impose au device Vulkan ses
	// extensions et son physical device AVANT sa création. Le simulateur, lui,
	// n'exige rien — le même code marche pour les deux.
	// TOUT se règle ici, PAR LE CODE : une application (ou son interface de
	// réglages) pilote la session sans dépendre de l'environnement. L'appel à
	// NkXrApplyEnvOverrides est le SEUL endroit où l'environnement entre — il
	// est explicite, et une application de production peut ne pas le faire.
	nkxr::NkXrSessionDesc xrDesc;
	xrDesc.window = &window;
	xrDesc.renderScale = 0.85f;   // mesuré : 1768x1781/œil à 66-70 i/s avec TAA
	xrDesc.halfRate = false;      // le moteur tient ~70 i/s : pas de verrou
	xrDesc.submitDepthLayer = true;
	nkxr::NkXrApplyEnvOverrides(xrDesc);
	const bool wantOpenXR = (xrDesc.backend == nkxr::NkXrBackendType::NK_XR_BACKEND_OPENXR);
	// Le backend CHOISI est dit AVANT la création. Sans cette ligne, un journal
	// qui commence par « système : NKXR Simulator » ne distingue pas « le casque
	// a échoué » de « le casque n'a jamais été demandé » : le second n'écrit
	// RIEN, et une absence ne se lit pas. C'est ce qui a coûté une enquête le
	// 16/08/2026, casque branché et runtime actif — la démo n'avait simplement
	// jamais tenté OpenXR.
	if (wantOpenXR) {
		logger.Info("[NKXRDemo] Backend demandé : OPENXR (NK_XR_BACKEND=openxr). Tout repli sur le simulateur sera journalisé.");
	}
	else {
		logger.Info("[NKXRDemo] Backend demandé : SIMULATEUR (valeur par défaut, AUCUN casque ne sera ouvert). "
					"NK_XR_BACKEND=openxr pour tenter un vrai casque.");
	}
	nkxr::NkXrSession *xrSession = nkxr::NkXrSession::Create(xrDesc);

	NkDeviceInitInfo devInfo{};
	devInfo.surface = window.GetSurfaceDesc();
	devInfo.width = (uint32)window.GetSize().width;
	devInfo.height = (uint32)window.GetSize().height;

	NkIDevice *device = nullptr;
	bool xrBound = false;
	nkxr::NkXrVulkanRequirements xrVkReqs; // doit survivre à la création du device
	const char *xrInstExt[32];
	const char *xrDevExt[32];
	if (xrSession != nullptr && wantOpenXR) {
		if (xrSession->GetVulkanRequirements(xrVkReqs)) {
			// Les listes OpenXR sont « séparées par espaces » : découpe en
			// place, les pointeurs restent dans xrVkReqs.
			devInfo.api = NkGraphicsApi::NK_GFX_API_VULKAN;
			devInfo.context.vulkan.extraInstanceExt = xrInstExt;
			devInfo.context.vulkan.extraInstanceExtCount =
				SplitExtensionList(xrVkReqs.instanceExtensions, xrInstExt, 32);
			devInfo.context.vulkan.extraDeviceExt = xrDevExt;
			devInfo.context.vulkan.extraDeviceExtCount = SplitExtensionList(xrVkReqs.deviceExtensions, xrDevExt, 32);
			devInfo.context.vulkan.pickPhysicalDevice = &NkXrPickPhysicalDevice;
			devInfo.context.vulkan.pickPhysicalDeviceUser = xrSession;
			device = NkDeviceFactory::CreateForApi(NkGraphicsApi::NK_GFX_API_VULKAN, devInfo);
#ifdef VR20_LIAISON_CASQUE_VULKAN // liaison au vrai casque : absente du kit R3D 1.1.0, donc coupee par defaut
			if (device != nullptr && device->IsValid()) {
				auto *vkDevice = static_cast<NkVulkanDevice *>(device);
				nkxr::NkXrVulkanBinding binding;
				binding.instance = vkDevice->GetVkInstance();
				binding.physicalDevice = vkDevice->GetNativePhysicalDevice();
				binding.device = vkDevice->GetVkDevice();
				binding.queueFamilyIndex = vkDevice->GetGraphicsQueueFamilyIndex();
				binding.queueIndex = 0;
				xrBound = xrSession->BindVulkan(binding);
			}
#endif
			if (!xrBound) {
				logger.Warn("[NKXRDemo] Liaison Vulkan/OpenXR échouée — repli sur le SIMULATEUR.");
			}
		}
		else {
			logger.Warn("[NKXRDemo] Runtime sans XR_KHR_vulkan_enable — sonde seule, repli SIMULATEUR.");
		}
		if (!xrBound) {
			// La sonde a pu réussir (2a) mais pas la liaison : l'identité du
			// casque est déjà au journal ; on repart proprement en simulé.
			nkxr::NkXrSession::Destroy(xrSession);
		}
	}
	if (device == nullptr || !device->IsValid()) {
		// Chemin simulateur (ou échec Vulkan) : device au choix de la machine,
		// sans les crochets XR.
		devInfo.api = NkGraphicsApi::NK_GFX_API_NONE;
		devInfo.context.vulkan.extraInstanceExtCount = 0;
		devInfo.context.vulkan.extraDeviceExtCount = 0;
		devInfo.context.vulkan.pickPhysicalDevice = nullptr;
		devInfo.context.vulkan.pickPhysicalDeviceUser = nullptr;
		if (device != nullptr) {
			NkDeviceFactory::Destroy(device);
		}
		{
			// VR20 : forcer l'API graphique (VR20_API = vulkan, dx12, dx11, opengl).
			// Sans la variable : choix automatique du moteur, comme avant.
			const char *apiEnv = getenv("VR20_API");
			NkGraphicsApi forced = NkGraphicsApi::NK_GFX_API_NONE;
			if (apiEnv != nullptr) {
				if (strcmp(apiEnv, "vulkan") == 0) forced = NkGraphicsApi::NK_GFX_API_VULKAN;
				else if (strcmp(apiEnv, "dx12") == 0) forced = NkGraphicsApi::NK_GFX_API_DX12;
				else if (strcmp(apiEnv, "dx11") == 0) forced = NkGraphicsApi::NK_GFX_API_DX11;
				else if (strcmp(apiEnv, "opengl") == 0) forced = NkGraphicsApi::NK_GFX_API_OPENGL;
			}
			// jalon 4 : VR20_VSYNC=0 coupe la vsync du PERIPHERIQUE (swapchain de la fenetre), pour mesurer
			// le cout reel d'une image sans l'arrondi a la periode d'affichage.
			if (EnvU64("VR20_VSYNC", 1u) == 0u) {
				devInfo.context.dx11.vsync = false;
				devInfo.context.dx11.allowTearing = true;
				devInfo.context.dx12.vsync = false;
				devInfo.context.vulkan.vsync = false;
				fprintf(stderr, "[VR20] vsync du peripherique coupee (VR20_VSYNC=0)\n");
			}
			if (forced != NkGraphicsApi::NK_GFX_API_NONE) {
				devInfo.api = forced;
				if (devInfo.context.api == NkGraphicsApi::NK_GFX_API_NONE) {
					devInfo.context.api = forced;
				}
				fprintf(stderr, "[VR20] API graphique FORCEE : %s\n", apiEnv);
				device = NkDeviceFactory::CreateForApi(forced, devInfo);
			}
			else {
				device = NkDeviceFactory::CreateAutoDetect(devInfo);
			}
			fprintf(stderr, "[VR20] API graphique retenue (code %d), device %s\n", (int)devInfo.api,
					(device != nullptr && device->IsValid()) ? "OK" : "KO");
		}
	}
	if (!device || !device->IsValid()) {
		logger.Error("[NKXRDemo] Création device KO");
		if (xrSession != nullptr) {
			nkxr::NkXrSession::Destroy(xrSession);
		}
		window.Close();
		return 2;
	}

	uint32 W = devInfo.width;
	uint32 H = devInfo.height;

	// Le compositeur possède la frame ; 2D seul, mais OFFSCREEN activé car
	// c'est LUI qui crée les cibles d'œil (leurs handles doivent vivre dans SA
	// NkTextureLibrary pour que DrawImage les connaisse — il n'existe aucun
	// import de texture RHI externe dans la bibliothèque).
	NkRendererConfig cfgMain = NkRendererConfig::For2D(devInfo.api, W, H);
	cfgMain.Enable(NK_SS_OFFSCREEN);
	// Casque lié : c'est xrWaitFrame qui cadence (72 Hz Quest 2) — la vsync
	// fenêtre à 60 Hz créerait un double-métronome et du judder dans le casque.
	// jalon 4 : VR20_VSYNC=0 coupe la vsync de la fenetre du simulateur, pour mesurer le cout reel
	// d'une image sans l'arrondi a la periode d'affichage (1 par defaut : comportement inchange).
	if (xrBound || EnvU64("VR20_VSYNC", 1u) == 0u) {
		cfgMain.vsync = false;
	}
	NkRenderer *rMain = NkRenderer::Create(device, cfgMain);
	if (!rMain) {
		logger.Error("[NKXRDemo] Init compositeur KO");
		NkDeviceFactory::Destroy(device);
		window.Close();
		return 3;
	}

	// ── 3) Repli simulateur si le casque n'a pas pris ─────────────────────────
	if (xrSession == nullptr) {
		if (wantOpenXR) {
			logger.Warn("[NKXRDemo] OpenXR indisponible — repli sur le SIMULATEUR.");
		}
		xrDesc.backend = nkxr::NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
		xrSession = nkxr::NkXrSession::Create(xrDesc);
	}
	if (xrSession == nullptr) {
		logger.Error("[NKXRDemo] Création session XR KO");
		NkRenderer::Destroy(rMain);
		NkDeviceFactory::Destroy(device);
		window.Close();
		return 4;
	}
	const nkxr::NkXrSystemInfo xrInfo = xrSession->GetSystemInfo();
	// Casque lié : le rendu se fait à la taille des swapchains du runtime —
	// recommandé × NK_XR_RENDER_SCALE (0,7 par défaut : 2080x2096 ×2 yeux
	// ≈ 8,7 Mpx, la 3070 Laptop bridée ne tiendra pas le plein tarif à 72 Hz ;
	// on monte l'échelle quand la mesure le permet). Simulateur : demi-fenêtre.
	uint32 eyeW = W / 2;
	uint32 eyeH = H;
	if (xrBound) {
		// 0,85 AVEC LE TAA : le meilleur couple MESURÉ sur Quest 2 + RTX 3070
		// Laptop bridée (2026-08-12) — 1768x1781 par œil, 66-70 i/s, GPU 6 ms,
		// et le lissage temporel par-dessus. Au-delà (0,9) le coût du TAA
		// explose brutalement — 27 ms, 21 i/s : c'est une falaise, pas une
		// pente. Sans TAA, 0,9 passe (68-71 i/s) mais l'image crénelle.
		const float32 renderScale = math::NkClamp(xrDesc.renderScale, 0.2f, 2.f);
		eyeW = uint32(float32(xrInfo.views[0].recommendedWidth) * renderScale);
		eyeH = uint32(float32(xrInfo.views[0].recommendedHeight) * renderScale);
		if (eyeW < 64u) {
			eyeW = 64u;
		}
		if (eyeH < 64u) {
			eyeH = 64u;
		}
		if (!xrSession->CreateHmdSwapchains(eyeW, eyeH)) {
			logger.Warn("[NKXRDemo] Swapchains casque KO : session réelle mais AUCUNE image ne partira au casque.");
		}
	}
	logger.Infof("[NKXRDemo] Système : %s (%s) — recommandé %ux%u par œil, rendu %ux%u.\n",
				 xrInfo.systemName, xrBound ? "SESSION CASQUE RÉELLE" : "simulateur",
				 xrInfo.views[0].recommendedWidth, xrInfo.views[0].recommendedHeight, eyeW, eyeH);

	if (xrBound) {
		// Cadence : la CHOISIR plutôt que la subir. NK_XR_HZ=0 laisse le
		// runtime décider ; sinon on demande la valeur proposée la plus proche
		// — demander un taux non proposé est refusé par la spec.
		float32 rates[16];
		const uint32 rateCount = xrSession->GetDisplayRefreshRates(rates, 16);
		if (rateCount > 0) {
			char rateList[256] = {};
			int written = 0;
			for (uint32 i = 0; i < rateCount && written < int(sizeof(rateList)) - 8; ++i) {
				written += snprintf(rateList + written, sizeof(rateList) - nk_size(written), "%.0f ", rates[i]);
			}
			logger.Infof("[NKXRDemo] Cadences proposées : %s(actuelle %.0f Hz)\n", rateList,
						 xrSession->GetDisplayRefreshRate());
			const float32 wanted = xrDesc.requestedRefreshRateHz;
			if (wanted > 0.f) {
				float32 best = rates[0];
				for (uint32 i = 1; i < rateCount; ++i) {
					if (math::NkAbs(rates[i] - wanted) < math::NkAbs(best - wanted)) {
						best = rates[i];
					}
				}
				logger.Infof("[NKXRDemo] Cadence demandée %.0f Hz -> %s.\n", best,
							 xrSession->RequestDisplayRefreshRate(best) ? "accordée" : "REFUSÉE");
			}
		}
		// Masque de visibilité : mesurer ce qu'il y a à gagner. Sa
		// CONSOMMATION (prépasse de profondeur) vit dans NKRenderer — note de
		// coordination posée ; ici on prouve que la géométrie arrive.
		for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
			nkxr::NkXrVisibilityMask mask;
			if (xrSession->GetVisibilityMask(nkxr::NkXrEye(e), mask)) {
				logger.Infof("[NKXRDemo] Masque de visibilité œil %u : %u sommets, %u triangles cachés.\n", e,
							 uint32(mask.vertices.Size()), uint32(mask.indices.Size() / 3u));
			}
			else {
				logger.Infof("[NKXRDemo] Masque de visibilité œil %u : non fourni par ce runtime.\n", e);
			}
		}
	}

	// Cibles d'œil + un renderer 3D complet par œil (mode partagé).
	logger.Infof("[VR20] Profil de rendu des yeux : %s\n",
				 (xrBound || EnvU64("VR20_PROFIL_VR", 0u) != 0u) ? "VR (SSAO et bloom coupes, ombres 1024 x 2 cascades)"
				                                                  : "simulateur (configuration ForGame du kit)");
	NkOffscreenTarget *eyeTargets[nkxr::NK_XR_EYE_COUNT] = { nullptr, nullptr };
	NkRenderer *rEye[nkxr::NK_XR_EYE_COUNT] = { nullptr, nullptr };
	nkxr::NkXrSwapchain *eyeSwapchains[nkxr::NK_XR_EYE_COUNT] = { nullptr, nullptr };
	for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
		NkOffscreenDesc od;
		od.width = eyeW;
		od.height = eyeH;
		od.hasDepth = true;
		od.hdr = false;
		od.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
		od.readable = true;
		od.readback = true; // captures d'agent par œil
		const char *eyeName = (e == 0) ? "NKXRDemo_OeilGauche" : "NKXRDemo_OeilDroit";
		od.name = eyeName;
		eyeTargets[e] = rMain->CreateOffscreen(od);
		if (eyeTargets[e] == nullptr) {
			logger.Errorf("[NKXRDemo] Cible œil %u KO\n", e);
			return 5;
		}

		NkRendererConfig cfgEye = NkRendererConfig::ForGame(devInfo.api, eyeW, eyeH);
		// Par œil : la 3D seule. Le 2D/texte/overlay appartient au compositeur,
		// et chaque sous-système en moins est une passe en moins × 2 yeux.
		cfgEye.Disable(NK_SS_RENDER2D);
		cfgEye.Disable(NK_SS_TEXT);
		cfgEye.Disable(NK_SS_OVERLAY);
		cfgEye.Enable(NK_SS_OFFSCREEN);
		// jalon 4 : VR20_PROFIL_VR=1 applique aussi dans le simulateur les reglages de rendu des yeux prevus
		// pour le casque (SSAO et bloom coupes, ombres 1024 sur 2 cascades, FXAA). Sans la variable : inchange.
		if (xrBound || EnvU64("VR20_PROFIL_VR", 0u) != 0u) {
			// VR : le SSAO (effet écran) scintille en TACHES NOIRES sur les
			// modèles sous les micro-mouvements permanents de la tête —
			// constaté par Rihen dans le casque. Coupé par défaut en VR
			// (pratique standard), NK_XR_SSAO=1 pour le remettre ; le GPU
			// libéré sert à monter NK_XR_RENDER_SCALE, la vraie arme
			// anti-aliasing tant que le MSAA œil n'est pas branché.
			cfgEye.postProcess.ssao = (EnvU64("NK_XR_SSAO", 0) != 0);
			cfgEye.postProcess.fxaa = true;
			// Bloom OFF par défaut en VR : une chaîne Dual-Kawase 11 passes,
			// PAR ŒIL, pour un halo qu'un casque rend à peine — c'est le
			// meilleur rapport ips gagnés / qualité perdue vers le 72 Hz.
			cfgEye.postProcess.bloom = (EnvU64("NK_XR_BLOOM", 0) != 0);
			// Ombres : 1024 au lieu de 2048 (×2 yeux) — la carte d'ombre est
			// rendue une fois PAR ŒIL tant que le graphe n'est pas partagé.
			cfgEye.shadow.resolution = uint32(EnvU64("NK_XR_SHADOW_RES", 1024));
			cfgEye.shadow.cascadeCount = uint32(EnvU64("NK_XR_SHADOW_CASCADES", 2));
			// TAA en VR : le piège habituel est l'historique PARTAGÉ entre les
			// deux yeux (fantômes garantis). Ici il ne peut pas se produire —
			// chaque œil a SON renderer, donc son propre historique. Le vrai
			// risque restant est le trainage sous rotation de tête : c'est un
			// jugement d'œil, d'où l'interrupteur. NK_XR_TAA=1 pour essayer.
			// (Le MSAA, lui, n'existe pas dans NKRenderer — champ mort,
			// signalé dans sa ROADMAP ; c'est un chantier à coordonner.)
			cfgEye.postProcess.taa = (EnvU64("NK_XR_TAA", 1) != 0);
		}
		rEye[e] = NkRenderer::Create(device, cfgEye);
		if (rEye[e] == nullptr) {
			logger.Errorf("[NKXRDemo] Renderer œil %u KO\n", e);
			return 6;
		}
		// L'override de taille va TOUJOURS avec la cible : sans lui le graphe
		// rendrait à la taille de la FENÊTRE dans une cible de demi-fenêtre.
		rEye[e]->SetRenderSizeOverride(eyeW, eyeH);
		rEye[e]->SetFinalColorTarget(rMain->GetTextures()->GetRHIHandle(eyeTargets[e]->GetColorResult()));
		rEye[e]->SetBackgroundColor({ 0.05f, 0.06f, 0.09f, 1.f });
		// Cascades d'ombres ancrées au MONDE (auto-fit aux casters) : sans ça,
		// la cascade se recale sur la caméra à chaque frame et les surfaces
		// clignotent clair/foncé dès que la tête bouge (le « swimming » déjà
		// documenté par Tutoriels3D/04-Camera). En VR la tête bouge TOUJOURS.
		if (auto *shadow = rEye[e]->GetShadow()) {
			shadow->GetConfig().autoFitDirectional = true;
		}

		// Les meubles : un maillage par meuble ET par oeil (chaque oeil a son
		// propre MeshSystem). Import renvoie le cube de repli si le fichier ne
		// charge pas : on le detecte et on le dit, au lieu de dessiner un faux cube.
		for (int i = 0; i < scene.n; ++i) {
			char chemin[600];
			snprintf(chemin, sizeof(chemin), "%s/%s", donnees, scene.m[i].fichier);
			NkMeshSystem *ms = rEye[e]->GetMeshSystem();
			meubleMesh[e][i] = ms->Import(NkString(chemin));
			if (meubleMesh[e][i].id == ms->GetCube().id) {
				logger.Errorf("[VR20] Oeil %u : le fichier %s ne s'est pas charge (cube de repli).\n", e, chemin);
			}
		}

		nkxr::NkXrSwapchainDesc scDesc;
		scDesc.width = eyeW;
		scDesc.height = eyeH;
		scDesc.imageCount = 1; // une cible par œil : le compositeur lit APRÈS le rendu
		scDesc.eye = nkxr::NkXrEye(e);
		scDesc.name = eyeName;
		eyeSwapchains[e] = xrSession->CreateSwapchain(scDesc);
		eyeSwapchains[e]->SetImageNative(0, uint64(rMain->GetTextures()->GetRHIHandle(eyeTargets[e]->GetColorResult()).id));
	}

	// ── 4) Actions ────────────────────────────────────────────────────────────
	nkxr::NkXrActionSet actions;
	const nkxr::NkXrActionHandle actSelect = actions.CreateAction(
		{ "selectionner", nkxr::NkXrActionType::NK_XR_ACTION_BOOL, nkxr::NkXrActionUsage::NK_XR_USAGE_SELECT });
	const nkxr::NkXrActionHandle actAim = actions.CreateAction(
		{ "viser", nkxr::NkXrActionType::NK_XR_ACTION_POSE, nkxr::NkXrActionUsage::NK_XR_USAGE_AIM_POSE });
	const nkxr::NkXrActionHandle actMove = actions.CreateAction(
		{ "deplacer", nkxr::NkXrActionType::NK_XR_ACTION_VEC2, nkxr::NkXrActionUsage::NK_XR_USAGE_MOVE });
	const nkxr::NkXrActionHandle actHaptic = actions.CreateAction(
		{ "vibrer", nkxr::NkXrActionType::NK_XR_ACTION_HAPTIC, nkxr::NkXrActionUsage::NK_XR_USAGE_HAPTIC });
	const nkxr::NkXrActionHandle actGrab = actions.CreateAction(
		{ "saisir", nkxr::NkXrActionType::NK_XR_ACTION_BOOL, nkxr::NkXrActionUsage::NK_XR_USAGE_GRAB });
	xrSession->AttachActionSet(actions);

	// ── 5) Événements fenêtre ─────────────────────────────────────────────────
	bool running = true;
	bool pendingResize = false;
	bool pendingRotate = false; // touche R : un quart de tour du meuble tenu
	uint32 pendingW = W, pendingH = H;
	NkEventSystem &events = NkEvents();

	events.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
		// La fenêtre EST l'affichage du simulateur : sans elle, inutile de
		// dérouler la fin de session en douceur.
		running = false;
	});
	events.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent *e) {
		if (e->GetKey() == NkKey::NK_ESCAPE) {
			// Échap suit le chemin PROPRE : RequestExit → STOPPING → End —
			// exactement ce qu'exigera le runtime du casque.
			xrSession->RequestExit();
		}
		else if (e->GetKey() == NkKey::NK_R) {
			pendingRotate = true;
		}
	});
	events.AddEventCallback<NkWindowResizeEvent>([&](NkWindowResizeEvent *e) {
		const uint32 w = (uint32)e->GetWidth(), h = (uint32)e->GetHeight();
		if (w >= 64 && h >= 32 && (w != W || h != H)) {
			// >= 64 : ApplyRenderSize refuse < 32 px, et un œil = w/2.
			pendingResize = true;
			pendingW = w;
			pendingH = h;
		}
	});

	// Souris façon FPS : cachée + confinée, la tête lit le delta brut.
	window.ShowMouse(false);
	window.ClipMouseToClient(true);

	// ── 6) Boucle principale ──────────────────────────────────────────────────
	nkxr::NkXrSpace stageSpace(nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE);
	uint64 frameIdx = 0;
	bool sessionRunning = false;
	// Mesure de cadence casque : les « déchirures » à basse cadence viennent
	// de la reprojection du compositeur — il faut des CHIFFRES, pas des
	// impressions, pour distinguer un artefact GPU d'un manque d'images.
	NkChrono paceChrono;
	uint64 paceLastFrame = 0;
	// Verrou DEMI-CADENCE (36 i/s pour un Quest 72 Hz) : mesuré 39-51 i/s
	// INSTABLES — le compositeur bascule sans cesse entre reprojection et
	// ASW, et chaque bascule se voit (saccades, cisaillements). Un rythme
	// STABLE à 72/2 vaut mieux qu'un rythme oscillant plus haut : l'ASW se
	// cale et lisse. NK_XR_HALF_RATE=0 pour le couper quand le moteur saura
	// tenir 72 (chantier d'optimisation deux-vues).
	const bool xrHalfRate = xrDesc.halfRate;
	NkChrono frameLimiter;
	// NK_XR_SHADOW=0 coupe les ombres de la scène : le plus gros poste de
	// coût GPU — l'interrupteur du test de cadence.
	// jalon 4 : ombres coupees par defaut dans le simulateur (mesure : -8 ms par image a deux yeux, aucun pixel
	// different sur deux vues, voir MESURES.md). Casque lie : ombres gardees. NK_XR_SHADOW=1 les remet.
	const bool xrShadowOn = (EnvU64("NK_XR_SHADOW", xrBound ? 1 : 0) != 0);
	// Vue moniteur : NK_XR_SPECTATOR=1 remplit la fenêtre avec l'œil gauche
	// (ce que voit le porteur) au lieu du côte à côte. Défaut = spectateur dès
	// qu'un vrai casque est lié : la fenêtre PC n'est alors plus un outil de
	// mise au point mais l'écran que REGARDE quelqu'un d'autre.
	const bool spectatorView = (EnvU64("NK_XR_SPECTATOR", xrBound ? 1 : 0) != 0);
	// jalon 4 : VR20_NB_YEUX=1 ne rend que l'oeil gauche, pour mesurer le cout de la stereo
	// (2 par defaut). A utiliser avec NK_XR_SPECTATOR=1 : l'image de l'oeil droit n'est alors plus
	// ni rendue ni affichee.
	const uint32 yeuxRendus = (EnvU64("VR20_NB_YEUX", 2u) == 1u) ? 1u : uint32(nkxr::NK_XR_EYE_COUNT);
	logger.Infof("[VR20] Mesure : %u oeil(s) rendu(s), vue moniteur : %s, ombres : %s\n", yeuxRendus,
				 spectatorView ? "un oeil en plein ecran" : "cote a cote", xrShadowOn ? "oui" : "non");
	// Locomotion au stick : un DÉCALAGE DE MONDE, jamais une écriture des
	// poses — le tracking reste la vérité, on déplace la scène sous lui.
	NkVec3f worldOffset(0.f, 0.f, 0.f);
	NkChrono locoChrono;

	// Temps d'image : on ignore les premières images (chargements), puis on
	// garde jusqu'à kSampleMax images. Intervalle = temps entre deux retours de
	// BeginFrame (attente comprise) ; travail = de BeginFrame à la fin d'EndFrame.
	constexpr uint32 kSampleMax = 4096u;
	constexpr uint64 kWarmupFrames = 120u;
	static double intervalSamples[kSampleMax];
	static double workSamples[kSampleMax];
	static double avantPresentSamples[kSampleMax]; // jalon 4 : de BeginFrame a juste avant Present
	static double presentSamples[kSampleMax];      // jalon 4 : Present + EndFrame de la fenetre
	// jalon 4 : VR20_ATTENTE_GPU=1 attend la fin du GPU avant Present : le temps "avant Present" est alors
	// le cout complet de l'image (CPU + GPU), sans l'attente de la fenetre.
	const bool attenteGpu = (EnvU64("VR20_ATTENTE_GPU", 0u) != 0u);
	uint32 sampleCount = 0;
	NkChrono intervalChrono;
	NkChrono workChrono;

	while (running && window.IsOpen()) {
		events.PollEvents();
		if (!running) {
			break;
		}

		// La pompe d'événements XR : c'est ELLE qui pilote le cycle de vie.
		nkxr::NkXrEvent xev;
		while (xrSession->PollEvent(xev)) {
			if (xev.type != nkxr::NkXrEventType::NK_XR_EVENT_STATE_CHANGED) {
				continue;
			}
			switch (xev.state) {
				case nkxr::NkXrSessionState::NK_XR_STATE_READY: {
					sessionRunning = xrSession->Begin();
					break;
				}
				case nkxr::NkXrSessionState::NK_XR_STATE_STOPPING: {
					xrSession->End();
					sessionRunning = false;
					break;
				}
				case nkxr::NkXrSessionState::NK_XR_STATE_EXITING: {
					running = false;
					break;
				}
				default: {
					break;
				}
			}
		}
		if (!running || !sessionRunning) {
			// Ne jamais tourner à vide en attendant un événement de session :
			// un cœur CPU à 100 % pour rien, et la fenêtre paraît figée.
			NkChrono::SleepMilliseconds(5);
			continue;
		}

		if (pendingResize) {
			pendingResize = false;
			W = pendingW;
			H = pendingH;
			rMain->OnResize(W, H);
			if (xrBound) {
				// Les tailles d'œil appartiennent aux swapchains du CASQUE :
				// la fenêtre n'est qu'un miroir, DrawImage remet à l'échelle.
				continue;
			}
			eyeW = W / 2;
			eyeH = H;
			for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
				eyeTargets[e]->Resize(eyeW, eyeH);
				rEye[e]->SetRenderSizeOverride(eyeW, eyeH);
				// La cible a pu être réallouée : re-pointer le graphe dessus.
				rEye[e]->SetFinalColorTarget(rMain->GetTextures()->GetRHIHandle(eyeTargets[e]->GetColorResult()));
				xrSession->DestroySwapchain(eyeSwapchains[e]);
				nkxr::NkXrSwapchainDesc scDesc;
				scDesc.width = eyeW;
				scDesc.height = eyeH;
				scDesc.imageCount = 1;
				scDesc.eye = nkxr::NkXrEye(e);
				eyeSwapchains[e] = xrSession->CreateSwapchain(scDesc);
				eyeSwapchains[e]->SetImageNative(0, uint64(rMain->GetTextures()->GetRHIHandle(eyeTargets[e]->GetColorResult()).id));
			}
		}

		// ── La boucle de frame XR ────────────────────────────────────────────
		nkxr::NkXrFrameState frameState;
		if (!xrSession->WaitFrame(frameState)) {
			continue;
		}
		xrSession->BeginFrame();
		++frameIdx;
		const double intervalMs = 1000.0 * intervalChrono.Reset().seconds;
		workChrono.Reset();
		double avantPresentMs = -1.0;
		double presentMs = -1.0;

		xrSession->SyncActions();
		nkxr::NkXrActionStateBool selectState;
		xrSession->GetActionStateBool(actSelect, selectState);
		// Front montant de « sélectionner » → pulsation haptique : la preuve
		// tactile que la chaîne actions marche dans les deux sens.
		if (selectState.changed && selectState.current) {
			xrSession->ApplyHaptic(actHaptic, 0.7f, 0.06f);
		}

		// Les poses des yeux, PRÉDITES pour l'instant d'affichage.
		nkxr::NkXrView views[nkxr::NK_XR_EYE_COUNT];
		const bool haveViews = xrSession->LocateViews(stageSpace, frameState.predictedDisplayTime, views);

		// Ce que le runtime dit VRAIMENT des deux yeux, journalisé une fois.
		// Ni le champ de vision ni l'écart interpupillaire n'apparaissaient
		// nulle part : impossible de répondre à « quels sont les quatre angles
		// de ce casque ? » autrement qu'en devinant.
		//
		// Les quatre angles sont SIGNÉS et le champ est ASYMÉTRIQUE : pour
		// l'œil gauche, l'angle vers la gauche est plus grand en valeur absolue
		// que celui vers la droite. C'est visible dans la sortie.
		{
			static bool viewsJournalisees = false;
			if (haveViews && !viewsJournalisees) {
				viewsJournalisees = true;
				for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
					logger.Infof("[NKXRDemo] Oeil %u : fov gauche %.2f droite %.2f "
								 "haut %.2f bas %.2f (degres) | position %.4f %.4f %.4f\n",
								 e,
								 views[e].fov.angleLeft * 180.f / math::NK_PI_F,
								 views[e].fov.angleRight * 180.f / math::NK_PI_F,
								 views[e].fov.angleUp * 180.f / math::NK_PI_F,
								 views[e].fov.angleDown * 180.f / math::NK_PI_F,
								 views[e].position.x, views[e].position.y, views[e].position.z);
				}
				const math::NkVec3f d = views[1].position - views[0].position;
				logger.Infof("[NKXRDemo] Ecart entre les deux yeux : %.1f mm\n",
							 1000.f * math::NkSqrt(d.x * d.x + d.y * d.y + d.z * d.z));
			}
		}

		// Locomotion au stick gauche (flèches sur le simulateur) : direction
		// du regard aplatie au sol — regarder en bas ne fait pas creuser.
		float32 locoDt = float32(locoChrono.Reset().seconds);
		if (locoDt < 0.f || locoDt > 0.25f) {
			locoDt = 1.f / 36.f;
		}
		nkxr::NkXrActionStateVec2 moveState;
		if (modeContinu && xrSession->GetActionStateVec2(actMove, moveState) && moveState.active && haveViews) {
			NkVec3f flatForward = nkxr::NkXrForward(views[0].orientation);
			flatForward.y = 0.f;
			const float32 forwardLen = flatForward.Len();
			if (forwardLen > 1e-4f) {
				flatForward = flatForward * (1.f / forwardLen);
				const NkVec3f flatRight(-flatForward.z, 0.f, flatForward.x);
				worldOffset = worldOffset +
							  (flatForward * moveState.current.y + flatRight * moveState.current.x) * (2.5f * locoDt);
			}
		}

		// Main droite (manette réelle ou main simulée) : localisée pour être
		// DESSINÉE dans la scène — la preuve visible du 6DoF des manettes.
		nkxr::NkXrPose aimPose;
		const bool haveHand = xrSession->LocateActionPose(actAim, stageSpace, frameState.predictedDisplayTime, aimPose);

		// ── Réaménagement et téléportation (jalon 2) ─────────────────────────
		// Le rayon part de la main et suit son orientation. Clic droit maintenu :
		// saisir le meuble visé, le faire glisser sur le sol, le poser au relâché.
		nkxr::NkXrActionStateBool grabState;
		xrSession->GetActionStateBool(actGrab, grabState);
		int meubleVise = -1;
		if (haveHand) {
			const NkVec3f ao = aimPose.position + worldOffset;
			const NkVec3f ad = nkxr::NkXrForward(aimPose.orientation);
			const vr20::Vec3 rayO = { ao.x, ao.y, ao.z };
			const vr20::Vec3 rayD = { ad.x, ad.y, ad.z };
			float solX = 0.f;
			float solZ = 0.f;
			const bool solOk = vr20::SolVise(rayO, rayD, solX, solZ);
			meubleVise = vr20::Viser(scene, rayO, rayD, 6.f);
			if (grabState.current) {
				if (scene.saisi < 0 && grabState.changed && meubleVise >= 0) {
					const vr20::Meuble &cible = scene.m[meubleVise];
					vr20::Saisir(scene, meubleVise, solOk ? solX : cible.x, solOk ? solZ : cible.z);
					xrSession->ApplyHaptic(actHaptic, 0.5f, 0.05f);
				}
				else if (scene.saisi >= 0 && solOk) {
					vr20::Deplacer(scene, solX, solZ);
				}
			}
			else if (scene.saisi >= 0) {
				const vr20::Meuble &pose = scene.m[scene.saisi];
				logger.Infof("[VR20] Meuble pose : %s en x=%.2f z=%.2f m, %d quart(s) de tour\n", pose.nom, pose.x,
							 pose.z, pose.quarts);
				vr20::Poser(scene);
				if (cheminArrangement[0] != '\0') {
				        char erreurSauve[160];
				        if (vr20::SauverMeubles(cheminArrangement, scene, erreurSauve, (int)sizeof(erreurSauve))) {
				                logger.Infof("[VR20] Arrangement sauvegarde dans %s\n", cheminArrangement);
				        }
				        else {
				                logger.Warnf("[VR20] Arrangement : sauvegarde impossible (%s)\n", erreurSauve);
				        }
				}
			}
			// Déplacement par téléportation : clic gauche sur un sol libre.
			if (!modeContinu && selectState.changed && selectState.current && scene.saisi < 0 && !fondu.actif) {
				if (!solOk) {
					logger.Info("[VR20] Teleportation refusee : le rayon ne touche pas le sol (baisse le regard).");
				}
				else if (!vr20::CibleTeleport(scene, solX, solZ)) {
					logger.Info("[VR20] Teleportation refusee : cible dans un meuble ou trop pres d'un mur.");
				}
				else {
					vr20::DemarrerFondu(fondu, solX, solZ, 0.12f);
					logger.Infof("[VR20] Teleportation vers x=%.2f z=%.2f m\n", solX, solZ);
				}
			}
		}
		if (pendingRotate) {
			pendingRotate = false;
			const vr20::Rotation tour = vr20::Tourner(scene);
			if (tour == vr20::Rotation::Faite) {
				const vr20::Meuble &t = scene.m[scene.saisi];
				logger.Infof("[VR20] Meuble tourne : %s, %d quart(s) de tour, en x=%.2f z=%.2f m\n", t.nom, t.quarts, t.x,
							 t.z);
			}
			else if (tour == vr20::Rotation::RienEnMain) {
				logger.Info("[VR20] Rotation refusee : rien en main (clic droit maintenu sur un meuble, puis R).");
			}
			else {
				logger.Info("[VR20] Rotation refusee : pas la place de tourner (mur ou autre meuble).");
			}
		}
		// Le déplacement a lieu pendant que l'écran est noir.
		if (vr20::AvancerFondu(fondu, locoDt) && haveViews) {
			const NkVec3f tete = (views[0].position + views[1].position) * 0.5f;
			worldOffset.x = fondu.cx - tete.x;
			worldOffset.z = fondu.cz - tete.z;
		}

		// Jalon 3 : le panneau (construit une fois, avec la vraie résolution de l'œil) et le son placé.
		if (haveViews) {
			const NkVec3f teteBrute = (views[0].position + views[1].position) * 0.5f;
			const NkVec3f teteMonde = teteBrute + worldOffset;
			if (!panneauPret) {
				const float32 champ = (views[0].fov.angleRight - views[0].fov.angleLeft) * 180.f / math::NK_PI_F;
				panneauPpd = vr20::PixelsParDegre(float32(eyeW), champ);
				panneau.cx = 0.f;
				panneau.cy = 1.7f;
				panneau.zp = -0.5f * room.width + 0.02f;
				// La place de lecture la plus lointaine : un des quatre coins de la zone où la téléportation
				// est permise (à 20 cm des murs), à la hauteur de la tête.
				const float32 bx = 0.5f * room.length - 0.20f;
				const float32 bz = 0.5f * room.width - 0.20f;
				const float32 coins[4][2] = { { -bx, -bz }, { bx, -bz }, { -bx, bz }, { bx, bz } };
				for (int k = 0; k < 4; ++k) {
					const float32 d = vr20::DistancePanneau(panneau, coins[k][0], teteMonde.y, coins[k][1]);
					if (d > panneauDmax) {
						panneauDmax = d;
					}
				}
				vr20::Construire(panneau, panneauDmax, panneauPpd);
				panneauPret = true;
				logger.Infof("[VR20] Panneau : densite %.1f pixels par degre (%u pixels sur %.1f degres), place la plus lointaine a %.2f m\n",
							 panneauPpd, (unsigned)eyeW, champ, panneauDmax);
				logger.Infof("[VR20] Panneau : lettre de %.1f mm (20 pixels demandent %.1f mm, la regle distance/57 demande %.1f mm), "
							 "soit %.1f pixels a cette place : %s\n",
							 panneau.lettre * 1000.f, vr20::HauteurLettreMin(panneauDmax, panneauPpd) * 1000.f,
							 vr20::HauteurLettreRegle(panneauDmax) * 1000.f,
							 vr20::PixelsLettre(panneau.lettre, panneauDmax, panneauPpd),
							 vr20::NomVerdict(vr20::VerdictPixels(vr20::PixelsLettre(panneau.lettre, panneauDmax, panneauPpd))));
				logger.Infof("[VR20] Panneau : %.2f x %.2f m, %d pave(s), centre en x=%.2f y=%.2f z=%.2f%s\n", panneau.largeur,
							 panneau.hauteur, panneau.nPaves, panneau.cx, panneau.cy, panneau.zp,
							 (panneau.largeur > 0.95f * room.length) ? " [TROP LARGE POUR LE MUR : raccourcir panneau.txt]" : "");
			}
			if (panneauPret) {
				panneauPoste = vr20::PosteVisiteur(panneau, teteMonde.x, teteMonde.y, teteMonde.z);
				panneauDist = vr20::DistancePanneau(panneau, teteMonde.x, teteMonde.y, teteMonde.z);
				panneauPixels = vr20::PixelsLettre(panneau.lettre, panneauDist, panneauPpd);
			}
			if (sonOk) {
				// L'auditeur : la tete PLUS le decalage de monde, avec l'avant ET le haut de la tete, a chaque image.
				const vr20::Vec3 oreille = vr20::PositionAuditeur({ teteBrute.x, teteBrute.y, teteBrute.z }, worldOffset.x, worldOffset.z);
				const NkVec3f avant = nkxr::NkXrForward(views[0].orientation);
				const NkVec3f haut = nkxr::NkXrUp(views[0].orientation);
				moteurSon.SetListenerPosition(oreille.x, oreille.y, oreille.z);
				moteurSon.SetListenerOrientation(avant.x, avant.y, avant.z, haut.x, haut.y, haut.z);
				sonB3Courant = vr20::RayonsBloques(scene, oreille, sonSource);
				moteurSon.SetSourceOcclusion(voixSon, vr20::Occlusion(sonB3Courant));
				sonDistCourante = vr20::Distance(oreille, sonSource.position);
				if (sonB3Courant != sonDernierB3 || std::fabs(sonDistCourante - sonDerniereDistance) > 0.5f) {
					logger.Infof("[VR20] Son : auditeur en x=%.2f y=%.2f z=%.2f m (tete %.2f %.2f + decalage %.2f %.2f), source a %.2f m, "
								 "gain attendu %.3f, occlusion %d/3\n",
								 oreille.x, oreille.y, oreille.z, teteBrute.x, teteBrute.z, worldOffset.x, worldOffset.z,
								 sonDistCourante, vr20::GainInverse(sonDistCourante, sonSource.distMin, sonSource.distMax),
								 sonB3Courant);
					sonDernierB3 = sonB3Courant;
					sonDerniereDistance = sonDistCourante;
				}
			}
		}

		// VRAIES MAINS (sans manettes) : 26 articulations par main quand le
		// casque les voit. Les deux systèmes coexistent — poser les manettes
		// suffit à passer de l'un à l'autre, aucun mode à basculer.
		nkxr::NkXrHand hands[2];
		bool haveHandJoints[2] = { false, false };
		for (uint32 h = 0; h < 2u; ++h) {
			haveHandJoints[h] = xrSession->LocateHand(nkxr::NkXrHandSide(h), stageSpace,
													  frameState.predictedDisplayTime, hands[h]);
		}

		// Cadence d'animation sur l'index de frame : le déterminisme des
		// captures avant le confort visuel — c'est une démo de VÉRIFICATION.
		const float32 animTime = float32(frameIdx) / 72.f;

		if (frameState.shouldRender && haveViews && rMain->BeginFrame()) {
			NkICommandBuffer *cmd = rMain->GetCmd();

			for (uint32 e = 0; e < yeuxRendus; ++e) {
				uint32 imageIndex = 0;
				eyeSwapchains[e]->AcquireImage(imageIndex);

				NkRenderer *r = rEye[e];
				NkRender3D *r3d = r->GetRender3D();
				// Ce que BeginFrame ferait si ce renderer possédait la frame
				// (mode partagé — oublier ResetFrame = UBOs piétinés entre
				// les deux yeux, le bug déjà payé par la passe miroir).
				r->FlushGraphRebuilds();
				r3d->ResetFrame();
				if (auto *mc = r->GetMaterialCollection()) {
					mc->Upload();
				}

				NkSceneContext sctx;
				sctx.camera = CameraFromXrView(views[e], worldOffset);
				sctx.time = animTime;
				sctx.ambientIntensity = 0.15f;
				NkLightDesc sun;
				sun.type = NkLightType::NK_DIRECTIONAL;
				sun.direction = { -0.4f, -1.f, -0.3f };
				sun.color = { 1.f, 0.95f, 0.85f };
				sun.intensity = 3.f;
				sun.castShadow = xrShadowOn;
				sun.shadowStatic = false;
				sctx.lights.PushBack(sun);

				r3d->BeginScene(sctx);
				SubmitRoom(r3d, r->GetMeshSystem(), room);
				for (int i = 0; i < scene.n; ++i) {
					const vr20::Meuble &m = scene.m[i];
					static const NkVec3f couleurs[5] = { { 0.70f, 0.50f, 0.30f }, { 0.60f, 0.62f, 0.66f },
														 { 0.85f, 0.88f, 0.92f }, { 0.45f, 0.62f, 0.78f },
														 { 0.30f, 0.65f, 0.65f } };
					NkDrawCall3D dc;
					dc.mesh = meubleMesh[e][i];
					dc.transform = NkMat4f::Translate(NkVec3f(m.x, 0.f, m.z)) *
								   NkMat4f::RotationY(math::NkAngle(90.f * float32(m.quarts)));
					const float32 demi = (vr20::DemiX(m) > vr20::DemiZ(m)) ? vr20::DemiX(m) : vr20::DemiZ(m);
					dc.aabb = { { m.x - demi, 0.f, m.z - demi }, { m.x + demi, m.h, m.z + demi } };
					dc.castShadow = false;
					dc.tint = (scene.saisi == i) ? NkVec3f{ 1.f, 0.55f, 0.15f }
							  : (meubleVise == i) ? NkVec3f{ 0.95f, 0.95f, 0.35f }
												  : couleurs[i % 5];
					dc.metallic = 0.f;
					dc.roughness = 0.7f;
					r3d->Submit(dc);
				}
				// Jalon 3 : le panneau, dans la scène. Un fond sombre et le texte en pavés clairs posés dessus.
				// Caché par les meubles, vu en perspective par chaque œil ; on ne le dessine pas derrière le mur.
				if (panneauPret && vr20::PosteVisiteur(panneau, views[e].position.x + worldOffset.x, views[e].position.y,
														views[e].position.z + worldOffset.z) != vr20::Poste::Dos) {
					NkMeshSystem *ms = r->GetMeshSystem();
					SubmitBox(r3d, ms, NkVec3f(panneau.cx, panneau.cy, panneau.zp + 0.010f),
							  NkVec3f(panneau.largeur, panneau.hauteur, 0.02f), NkVec3f(0.04f, 0.05f, 0.08f));
					for (int b = 0; b < panneau.nPaves; ++b) {
						const vr20::Pave &pv = panneau.paves[b];
						SubmitBox(r3d, ms,
								  NkVec3f(panneau.cx + 0.5f * (pv.x0 + pv.x1), panneau.cy + 0.5f * (pv.y0 + pv.y1), panneau.zp + 0.024f),
								  NkVec3f(pv.x1 - pv.x0, pv.y1 - pv.y0, 0.008f), NkVec3f(1.f, 0.96f, 0.80f));
					}
				}
				if (haveHand) {
					// La main droite : un petit pavé allongé qui suit la
					// manette (ou la main simulée) — orientation comprise.
					NkDrawCall3D dc;
					dc.mesh = r->GetMeshSystem()->GetCube();
					const NkVec3f handPos = aimPose.position + worldOffset;
					dc.transform = NkMat4f::Translate(handPos) * aimPose.orientation.ToMat4() *
								   NkMat4f::Scale({ 0.05f, 0.05f, 0.16f });
					dc.aabb = { { handPos.x - 0.2f, handPos.y - 0.2f, handPos.z - 0.2f },
								{ handPos.x + 0.2f, handPos.y + 0.2f, handPos.z + 0.2f } };
					dc.tint = selectState.current ? NkVec3f{ 1.f, 0.3f, 0.2f } : NkVec3f{ 0.2f, 0.9f, 1.f };
					dc.metallic = 0.f;
					dc.roughness = 0.4f;
					dc.castShadow = false;
					r3d->Submit(dc);
				}
				// Vraies mains : une petite sphère par articulation, au rayon
				// que donne le runtime — un « squelette de perles » suffit à
				// prouver le suivi ; le maillage skinné viendra avec un
				// modèle de main (NK3DModeler).
				for (uint32 h = 0; h < 2u; ++h) {
					if (!haveHandJoints[h]) {
						continue;
					}
					for (uint32 j = 0; j < nkxr::NK_XR_HAND_JOINT_COUNT; ++j) {
						const nkxr::NkXrHandJoint &joint = hands[h].joints[j];
						if (!joint.valid) {
							continue;
						}
						const NkVec3f jointPos = joint.position + worldOffset;
						const float32 radius = (joint.radius > 0.f) ? joint.radius : 0.008f;
						NkDrawCall3D dc;
						dc.mesh = r->GetMeshSystem()->GetSphere();
						dc.transform = NkMat4f::Translate(jointPos) *
									   NkMat4f::Scale({ radius * 2.f, radius * 2.f, radius * 2.f });
						dc.aabb = { { jointPos.x - 0.05f, jointPos.y - 0.05f, jointPos.z - 0.05f },
									{ jointPos.x + 0.05f, jointPos.y + 0.05f, jointPos.z + 0.05f } };
						dc.tint = (h == 0) ? NkVec3f{ 0.3f, 1.f, 0.5f } : NkVec3f{ 1.f, 0.8f, 0.3f };
						dc.metallic = 0.f;
						dc.roughness = 0.5f;
						dc.castShadow = false;
						r3d->Submit(dc);
					}
				}
				// Le graphe de l'œil s'exécute sur le command buffer du
				// COMPOSITEUR, avant son Present (passes imbriquées interdites).
				if (auto *graph = r->GetRenderGraph()) {
					graph->Execute(cmd);
				}

				eyeSwapchains[e]->ReleaseImage();
			}

			// Composition côte à côte + HUD, dans la passe Overlay2D de rMain.
			NkOverlayRenderer *overlay = rMain->GetOverlay();
			NkRender2D *r2d = rMain->GetRender2D();
			if (overlay && r2d) {
				overlay->BeginOverlay(cmd, W, H);
				if (spectatorView) {
					// Vue MONITEUR : un seul œil en plein écran — ce que voit
					// le porteur du casque, lisible par un formateur ou une
					// caméra. Coût nul : l'image est déjà rendue, on la
					// présente autrement. (Le côte à côte reste le mode de
					// mise au point, il montre la stéréo elle-même.)
					const float32 srcAspect = float32(eyeW) / float32(eyeH > 0u ? eyeH : 1u);
					const float32 dstAspect = float32(W) / float32(H > 0u ? H : 1u);
					NkRectF dst{ 0.f, 0.f, float32(W), float32(H) };
					// Respecter les proportions du casque : des barres plutôt
					// qu'un visage étiré — un formateur juge une posture.
					if (srcAspect > dstAspect) {
						dst.height = float32(W) / srcAspect;
						dst.y = (float32(H) - dst.height) * 0.5f;
					}
					else {
						dst.width = float32(H) * srcAspect;
						dst.x = (float32(W) - dst.width) * 0.5f;
					}
					r2d->DrawImage(eyeTargets[0]->GetColorResult(), dst);
				}
				else {
					r2d->DrawImage(eyeTargets[0]->GetColorResult(), { 0.f, 0.f, float32(W) * 0.5f, float32(H) });
					r2d->DrawImage(eyeTargets[1]->GetColorResult(),
								   { float32(W) * 0.5f, 0.f, float32(W) * 0.5f, float32(H) });
					// Séparateur central : sans lui, l'œil cherche la couture.
					r2d->FillRect({ float32(W) * 0.5f - 1.f, 0.f, 2.f, float32(H) }, { 0.f, 0.f, 0.f, 1.f });
				}
				// Fondu au noir de la téléportation (écran du simulateur).
				const float32 noir = vr20::OpaciteFondu(fondu);
				if (noir > 0.001f) {
					r2d->FillRect({ 0.f, 0.f, float32(W), float32(H) }, { 0.f, 0.f, 0.f, noir });
				}
				char hudRoom[200];
				snprintf(hudRoom, sizeof(hudRoom), "piece %.2f x %.2f x %.2f m - %s", room.length, room.width,
						 room.height, room.provisional ? "DIMENSIONS DE SUBSTITUTION, PAS DES MESURES" : "cotes fournies");
				overlay->DrawText({ 12.f, 20.f }, "VR-20 — pièce à l'échelle et meubles : stéréo SIMULÉE (NKXR Simulator)");
				overlay->DrawText({ 12.f, 40.f }, hudRoom);
				overlay->DrawText({ 12.f, 60.f }, "souris = tête | ZQSD/WASD | Espace/C = monter/descendre | Échap = quitter");
				overlay->DrawText({ 12.f, 80.f }, "clic droit maintenu = saisir | R = quart de tour | clic gauche = se téléporter");
				{
					int mesures = 0;
					for (int i = 0; i < scene.n; ++i) {
						mesures += scene.m[i].mesure ? 1 : 0;
					}
					char hudMeubles[220];
					if (scene.saisi >= 0) {
						snprintf(hudMeubles, sizeof(hudMeubles), "en main : %s (%s) | %d meuble(s) sur %d aux cotes mesurees",
								 scene.m[scene.saisi].nom,
								 scene.m[scene.saisi].mesure ? "cotes mesurees" : "DIMENSIONS DE SUBSTITUTION", mesures,
								 scene.n);
					}
					else {
						snprintf(hudMeubles, sizeof(hudMeubles), "%d meuble(s), %d aux cotes mesurees (les autres : dimensions de substitution)",
								 scene.n, mesures);
					}
					overlay->DrawText({ 12.f, 100.f }, hudMeubles);
				}
				if (panneauPret) {
					char hudPanneau[240];
					snprintf(hudPanneau, sizeof(hudPanneau), "panneau : %s a %.1f m | lettre %.0f mm = %.1f pixels (%s) | %.1f px/deg",
							 vr20::NomPoste(panneauPoste), panneauDist, panneau.lettre * 1000.f, panneauPixels,
							 vr20::NomVerdict(vr20::VerdictPixels(panneauPixels)), panneauPpd);
					overlay->DrawText({ 12.f, 120.f }, hudPanneau);
				}
				if (sonOk) {
					char hudSon[200];
					snprintf(hudSon, sizeof(hudSon), "son : source a %.1f m | gain attendu %.2f | occlusion %d/3 (rayons bloques)",
							 sonDistCourante, vr20::GainInverse(sonDistCourante, sonSource.distMin, sonSource.distMax), sonB3Courant);
					overlay->DrawText({ 12.f, 140.f }, hudSon);
				}
				// Jalon 4 : le premier croisement (le panneau l'annonce) et les consignes, qui ne sont plus sur le panneau.
				overlay->DrawText({ 12.f, 160.f }, hudCroisement);
				overlay->DrawText({ 12.f, 180.f }, "clic droit : saisir | R : tourner | clic gauche : aller");
				overlay->EndOverlay();
			}

			if (attenteGpu) {
				device->WaitIdle();
			}
			avantPresentMs = 1000.0 * workChrono.Elapsed().seconds;
			rMain->Present();
			rMain->EndFrame();
			presentMs = 1000.0 * workChrono.Elapsed().seconds - avantPresentMs;

			// Casque : remettre nos deux yeux au compositeur — copie vers les
			// images du runtime + couche de projection au EndFrame session.
			// APRÈS le Present : notre soumission GPU suit la sienne dans la
			// file, le compositeur attend la fin par Acquire/Wait.
#if defined(VR20_CASQUE)
			if (xrBound) {
				auto *vkDevice = static_cast<NkVulkanDevice *>(device);
				const uint64 imageLeft = uint64(uintptr_t(
					vkDevice->GetVkImage(rMain->GetTextures()->GetRHIHandle(eyeTargets[0]->GetColorResult()).id)));
				const uint64 imageRight = uint64(uintptr_t(
					vkDevice->GetVkImage(rMain->GetTextures()->GetRHIHandle(eyeTargets[1]->GetColorResult()).id)));
				// La PROFONDEUR part avec la couleur : le compositeur peut
				// alors reprojeter en translation (moins de sauts visibles).
				const uint64 depthLeft = uint64(uintptr_t(
					vkDevice->GetVkImage(rMain->GetTextures()->GetRHIHandle(eyeTargets[0]->GetDepthResult()).id)));
				const uint64 depthRight = uint64(uintptr_t(
					vkDevice->GetVkImage(rMain->GetTextures()->GetRHIHandle(eyeTargets[1]->GetDepthResult()).id)));
				xrSession->SubmitEyes(views, imageLeft, imageRight, eyeW, eyeH, depthLeft, depthRight, 0.05f, 200.f);
			}
#endif
		}

		// EndFrame TOUJOURS soumis (même sans rendu) : la boucle reste calée.
		nkxr::NkXrLayerProjection projLayer;
		projLayer.space = nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE;
		for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
			projLayer.views[e].pose.position = views[e].position;
			projLayer.views[e].pose.orientation = views[e].orientation;
			projLayer.views[e].fov = views[e].fov;
			projLayer.views[e].swapchain = eyeSwapchains[e];
			projLayer.views[e].imageIndex = eyeSwapchains[e]->GetLastReleasedIndex();
		}
		nkxr::NkXrFrameEndInfo endInfo;
		endInfo.displayTime = frameState.predictedDisplayTime;
		endInfo.projection = haveViews ? &projLayer : nullptr;
		xrSession->EndFrame(endInfo);
		const double workMs = 1000.0 * workChrono.Elapsed().seconds;
		if (frameIdx > kWarmupFrames && sampleCount < kSampleMax) {
			intervalSamples[sampleCount] = intervalMs;
			workSamples[sampleCount] = workMs;
			avantPresentSamples[sampleCount] = avantPresentMs;
			presentSamples[sampleCount] = presentMs;
			++sampleCount;
		}

		// Casque posé / app masquée : xrWaitFrame ne freine plus rien (mesuré
		// 2400 i/s à brûler un cœur pour zéro image). La boucle doit rester
		// synchronisée, mais elle peut respirer.
		if (!frameState.shouldRender) {
			NkChrono::SleepMilliseconds(4);
		}

		// Demi-cadence : compléter la frame jusqu'à 2 périodes d'affichage
		// (dormir le reliquat) — le compositeur reçoit un battement régulier.
		if (xrBound && xrHalfRate && frameState.predictedDisplayPeriod > 0) {
			const float64 targetSeconds = 2.0 * float64(frameState.predictedDisplayPeriod) * 1e-9;
			const float64 elapsedSeconds = frameLimiter.Elapsed().seconds;
			if (elapsedSeconds < targetSeconds) {
				NkChrono::SleepNanoseconds(int64((targetSeconds - elapsedSeconds) * 1e9));
			}
			frameLimiter.Reset();
		}

		// Cadence réelle toutes les ~144 frames (2 s à 72 Hz) quand le casque
		// est lié : c'est le chiffre qui explique (ou innocente) le compositeur.
		if (xrBound && frameIdx - paceLastFrame >= 144u) {
			const float64 seconds = paceChrono.Reset().seconds;
			const float64 fps = float64(frameIdx - paceLastFrame) / (seconds > 1e-6 ? seconds : 1.0);
			// Notre cadence ET celle mesurée par le COMPOSITEUR : c'est lui
			// qui sait où part le temps (et combien de frames il a dû
			// réafficher — la cause exacte des « sauts »).
			nkxr::NkXrPerfMetrics metrics;
			if (xrSession->GetPerfMetrics(metrics) && metrics.available) {
				logger.Infof("[NKXRDemo] Cadence %.1f i/s (%.1f ms) | app CPU %.2f GPU %.2f ms | compositeur CPU "
							 "%.2f GPU %.2f ms | frames rejouees %d | latence %.1f ms\n",
							 fps, 1000.0 / (fps > 1e-6 ? fps : 1.0), metrics.appCpuMs, metrics.appGpuMs,
							 metrics.compositorCpuMs, metrics.compositorGpuMs, metrics.staleFrames,
							 metrics.appMotionToPhotonMs);
			}
			else {
				logger.Infof("[NKXRDemo] Cadence casque : %.1f i/s (%.1f ms/frame).\n", fps,
							 1000.0 / (fps > 1e-6 ? fps : 1.0));
			}
			paceLastFrame = frameIdx;
		}

		// ── Crochets d'agent ─────────────────────────────────────────────────
		if (shotFrame != 0 && frameIdx == shotFrame) {
			device->WaitIdle();
			char path[256];
			snprintf(path, sizeof(path), "%s_L.png", shotPrefix);
			const bool okL = eyeTargets[0]->Capture(path);
			snprintf(path, sizeof(path), "%s_R.png", shotPrefix);
			const bool okR = eyeTargets[1]->Capture(path);
			logger.Infof("[NKXRDemo] NK_XR_SHOT frame %llu -> %s_{L,R}.png (%s/%s)\n",
						 (unsigned long long)frameIdx, shotPrefix, okL ? "ok" : "ECHEC", okR ? "ok" : "ECHEC");
		}
		if (exitFrame != 0 && frameIdx == exitFrame) {
			xrSession->RequestExit();
		}
	}

	// ── 6 bis) Rapport du temps d'image ───────────────────────────────────────
	if (sampleCount > 0u) {
		// jalon 4 : repartition des intervalles par tranche de 1 ms (avant le tri de ComputeStats), pour voir si les
		// images se regroupent sur 16,7 / 33,3 / 50 ms (image calee sur l'ecran) ou s'etalent.
		{
			uint32 tranches[81] = {};
			for (uint32 i = 0; i < sampleCount; ++i) {
				uint32 t = uint32(intervalSamples[i]);
				if (t > 80u) {
					t = 80u;
				}
				++tranches[t];
			}
			char ligneTranches[1024];
			size_t ecrit = 0;
			ligneTranches[0] = 0;
			for (uint32 t = 0; t <= 80u && ecrit + 24u < sizeof(ligneTranches); ++t) {
				if (tranches[t] != 0u) {
					ecrit += size_t(snprintf(ligneTranches + ecrit, sizeof(ligneTranches) - ecrit, "%u:%u ", t, tranches[t]));
				}
			}
			logger.Infof("[VR20] Repartition des intervalles (tranche de 1 ms : nombre d'images) : %s\n", ligneTranches);
		}
		const TimeStats interval = ComputeStats(intervalSamples, sampleCount);
		const TimeStats work = ComputeStats(workSamples, sampleCount);
		logger.Infof("[VR20] Temps d'image sur %u images : intervalle mediane %.3f moyenne %.3f max %.3f min %.3f ms | "
					 "travail mediane %.3f moyenne %.3f max %.3f min %.3f ms\n",
					 sampleCount, interval.median, interval.mean, interval.maxValue, interval.minValue, work.median,
					 work.mean, work.maxValue, work.minValue);
		const TimeStats avantPresent = ComputeStats(avantPresentSamples, sampleCount);
		const TimeStats present = ComputeStats(presentSamples, sampleCount);
		logger.Infof("[VR20] Decoupage (attente GPU %s) : avant Present mediane %.3f moyenne %.3f max %.3f min %.3f ms | "
					 "Present et EndFrame mediane %.3f moyenne %.3f max %.3f min %.3f ms\n",
					 attenteGpu ? "OUI" : "non", avantPresent.median, avantPresent.mean, avantPresent.maxValue,
					 avantPresent.minValue, present.median, present.mean, present.maxValue, present.minValue);
		FILE *report = fopen("temps_image.txt", "w");
		if (report != nullptr) {
			fprintf(report, "VR-20 temps d'image (simulateur NKXR)\n");
			fprintf(report, "systeme: %s\n", xrInfo.systemName);
			fprintf(report, "images mesurees: %u (apres %u images d'echauffement)\n", sampleCount,
					(unsigned)kWarmupFrames);
			fprintf(report, "piece (m): %.2f x %.2f x %.2f (%s)\n", room.length, room.width, room.height,
					room.provisional ? "substitution, pas des mesures" : "cotes fournies");
			fprintf(report, "intervalle entre deux images (ms): mediane %.3f moyenne %.3f max %.3f min %.3f\n",
					interval.median, interval.mean, interval.maxValue, interval.minValue);
			fprintf(report, "travail de l'image (ms): mediane %.3f moyenne %.3f max %.3f min %.3f\n", work.median,
					work.mean, work.maxValue, work.minValue);
			fclose(report);
		}
	}
	else {
		logger.Warn("[VR20] Aucune image mesuree (moins de 120 images ?) : temps d'image non ecrit.");
	}

	// ── 7) Fermeture propre ───────────────────────────────────────────────────
	if (sonOk) {
		moteurSon.Stop(voixSon);
		moteurSon.Shutdown();
	}
	device->WaitIdle();
	for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
		if (eyeSwapchains[e] != nullptr) {
			xrSession->DestroySwapchain(eyeSwapchains[e]);
		}
		NkRenderer::Destroy(rEye[e]);
		rMain->DestroyOffscreen(eyeTargets[e]);
	}
	nkxr::NkXrSession::Destroy(xrSession);
	NkRenderer::Destroy(rMain);
	NkDeviceFactory::Destroy(device);
	window.Close();
	logger.Info("[NKXRDemo] Terminé proprement.");
	return 0;
}
