#!/usr/bin/env python3
"""Mesure, sur une capture PNG, la hauteur en pixels des lettres du panneau.

Usage : python mesure_lettre.py image.png x0 y0 x1 y1 [bandes]

(x0, y0, x1, y1) est la boite qui entoure le panneau dans l'image, relevee
a la main. Le texte est clair sur fond sombre : un pixel est du texte si sa
luminance depasse 110, a mi-chemin entre le creme du texte et le bleu nuit du
fond. Les composantes connexes (8 voisins) sont des lettres ; on garde celles
qui tiennent dans le panneau (on ecarte le mur qui entre dans la boite quand
le panneau est vu de biais). La boite est coupee en `bandes` tranches
verticales (3 par defaut : gauche, centre, droite) ; pour chacune on donne la
hauteur de lettre (90e centile des hauteurs de composantes) et la largeur
mediane des lettres les plus hautes.
"""
import sys

import numpy as np
from PIL import Image
from scipy import ndimage


def mesurer(chemin, x0, y0, x1, y1, bandes=3):
    img = np.asarray(Image.open(chemin).convert("RGB")).astype(float)
    zone = img[y0:y1 + 1, x0:x1 + 1].mean(axis=2)
    lab, n = ndimage.label(zone > 110, structure=np.ones((3, 3)))
    lettres = []
    for i, s in enumerate(ndimage.find_objects(lab)):
        haut = s[0].stop - s[0].start
        larg = s[1].stop - s[1].start
        aire = int((lab[s] == i + 1).sum())
        if aire >= 12 and aire <= 800 and haut <= 0.35 * (y1 - y0 + 1):
            lettres.append(((s[1].start + s[1].stop) / 2.0, haut, larg))
    largeur_boite = x1 - x0 + 1
    print(f"{chemin}: {len(lettres)} lettres, boite {largeur_boite} x {y1 - y0 + 1} pixels")
    for b in range(bandes):
        debut = b * largeur_boite / bandes
        fin = (b + 1) * largeur_boite / bandes
        hs = [h for cx, h, w in lettres if debut <= cx < fin]
        if not hs:
            print(f"  bande {b + 1}/{bandes}: aucune lettre")
            continue
        h90 = float(np.percentile(hs, 90))
        ws = [w for cx, h, w in lettres if debut <= cx < fin and h >= h90 - 1]
        print(f"  bande {b + 1}/{bandes}: {len(hs)} lettres, hauteur {h90:.0f} px, largeur mediane {np.median(ws):.0f} px")


if __name__ == "__main__":
    if len(sys.argv) < 6:
        print(__doc__)
        sys.exit(1)
    a = sys.argv
    mesurer(a[1], int(a[2]), int(a[3]), int(a[4]), int(a[5]), int(a[6]) if len(a) > 6 else 3)
