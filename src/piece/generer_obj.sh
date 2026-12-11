#!/bin/bash
# Génère un fichier .obj (une boîte) par meuble de objets.txt, aux dimensions du fichier.
# Usage : bash generer_obj.sh      (depuis ce dossier)
# La boîte est centrée sur x = z = 0, posée sur y = 0, en mètres, avec ses normales : une
# face = quatre sommets, pour un éclairage net des arêtes.
export LC_ALL=C
cd "$(dirname "$0")" || exit 1
mkdir -p objets
grep -v '^[[:space:]]*#' objets.txt | grep -v '^[[:space:]]*$' | while read -r nom fichier l p h x z q mesure; do
  awk -v l="$l" -v p="$p" -v h="$h" -v nom="$nom" 'BEGIN {
    a = l / 200; b = p / 200; H = h / 100;
    printf "# %s : boite %.2f x %.2f x %.2f m, generee par generer_obj.sh\n", nom, l / 100, p / 100, H;
    printf "o %s\n", nom;
    n = 0;
    # face : normale, puis quatre sommets (sens trigonometrique vu de l exterieur)
    face(0, 1, 0,  -a,H,-b,  -a,H,b,  a,H,b,  a,H,-b);
    face(0,-1, 0,  -a,0,-b,   a,0,-b,  a,0,b, -a,0,b);
    face(1, 0, 0,   a,0,-b,   a,H,-b,  a,H,b,  a,0,b);
    face(-1,0, 0,  -a,0,b,   -a,H,b,  -a,H,-b,-a,0,-b);
    face(0, 0, 1,  -a,0,b,    a,0,b,   a,H,b, -a,H,b);
    face(0, 0,-1,   a,0,-b,  -a,0,-b, -a,H,-b, a,H,-b);
    for (i = 0; i < 6; ++i) {
      printf "f %d//%d %d//%d %d//%d %d//%d\n", 4*i+1, i+1, 4*i+2, i+1, 4*i+3, i+1, 4*i+4, i+1;
    }
  }
  function face(nx, ny, nz, x1,y1,z1, x2,y2,z2, x3,y3,z3, x4,y4,z4) {
    printf "v %.4f %.4f %.4f\nv %.4f %.4f %.4f\nv %.4f %.4f %.4f\nv %.4f %.4f %.4f\n", x1,y1,z1, x2,y2,z2, x3,y3,z3, x4,y4,z4;
    normales[++n] = nx " " ny " " nz;
  }' > "$fichier.tmp" || exit 1
  # les normales viennent après les sommets : on les ajoute devant les faces
  awk 'BEGIN{ split("0 1 0|0 -1 0|1 0 0|-1 0 0|0 0 1|0 0 -1", N, "|") }
       /^f /{ if (!d) { for (i=1;i<=6;i++) print "vn " N[i]; d=1 } } { print }' "$fichier.tmp" > "$fichier" && rm -f "$fichier.tmp"
  echo "genere : $fichier ($l x $p x $h cm, mesure=$mesure)"
done
