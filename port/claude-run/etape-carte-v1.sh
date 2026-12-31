#!/bin/zsh
# etape-carte-v1.sh BUILD (8 novembre, complétée le 10 novembre par la session carte-fidèle) : carte du monde 1 dessinée comme
# dans le jeu, puis carte → vaisseau → retour, Mario debout. Un jeu. Écrit toujours un verdict.
# Partie carte : saut au vaisseau (scénario 2), panneau téléporté, carte vers 46 s (plus tard si le Mac est chargé), captures.
# Référence Dolphin : claude-carte-v1/ref/carte-monde1-dolphin.png (vraie carte, même moment de la partie, ouverte au vaisseau).
# Critères ajoutés le 10 novembre (patch claude-carte-v1/carte-fidele.patch.py) :
# - caméras de zone lues dans WorldMapCamera.arc (DOL 0x804EB320) ;
# - caméra réelle de la zone 00 [droite] (CAM_TYPE_2D_SLIDE, DOL 0x804F82C0) : hauteur 25000-30000, visée inclinée de 38°
#   (composante y de la direction entre -0.66 et -0.56). c193 : hauteur 6790, y -0.45 (FAIL) ;
# - image : Lubba à sa place sur la carte, pas en premier plan (part de violet < 3 %) ; routes fines (jaune < 4 %).
#   c193 : violet 3,4 %, jaune 4,7 % ; f1 (caméra seule) : violet 11,8 % ; Dolphin : voir ref/mesures.txt.
# Partie retour : A sur le point 0 (vaisseau) à l'image 2400 de la carte ; le DOL (0x804D63F0) ramène au scénario 2 ; Mario doit
# être debout (sol=1) sur le pont transformé.
# Partie allers-retours (11 novembre) : second jeu de 400 s, la carte s'ouvre puis A ramène au vaisseau, en boucle
# (PETARI_V1_CARTE=600:A) ; au moins ETAPE_AR_MIN (8) allers-retours réussis et aucun plantage (le plantage visé :
# « Reader overrun » de la FIFO GX au retour carte → vaisseau). ETAPE_AR=0 saute cette partie.
# Partie entrées (11 novembre, carte-entrees.patch.py, partie de Nicolas sur c206) : à la première ouverture, Lubba dit les deux
# pages de WorldMapNewsStartWorld01 (Dolphin ref/garde g-p8 à f-p12) ; les appuis A de manette (PETARI_V1_TOUCHES, images
# remplacés le 11 nov. par des A de manette en images de carte, IMAGE:a, actifs seulement pendant le dialogue) les font défiler ; A sur le vaisseau zoome d'abord (Dolphin f-p13), un second A part.
# ETAPE_RUN (test hors intégration) : dossier de travail à la place de claude-run (copie légère).
G="$HOME/Library/Application Support/galaxy2-lab"; R="${ETAPE_RUN:-$G/claude-run}"; B=$1; E="etape-$B-carte"; S=0; cd "$R" || exit 1
PU="$G/claude-v1/tools/page-unie.py"; MC="$G/claude-carte-v1/tools/mesure-carte.py"
ok() { print -r -- "PASS carte $1"; }; ko() { print -r -- "FAIL carte $1"; S=1; }
LA=""; for f in {60..1500..60}; do LA="${LA}${f}:a;"; done  # A de manette en images de carte, seulement pendant le dialogue de Lubba (ignores apres)
# 11 nov. (c207) : carte ouverte vers 42 s, Lubba fini vers 62 s, A de carte 2500 (zoom du vaisseau) vers 84 s : la mesure prend la capture de 70 s.
/bin/zsh sonde-vaisseau.sh $B $E 150 "70 84 90 105 120 135" PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU_SCENARIO=2 PETARI_V1_PANNEAU_TP=600 "PETARI_V1_CARTE=${LA}2500:A;2540:A" > /dev/null 2>&1
L=$R/$E/stderr.log
[ -s "$L" ] || { ko "jeu non lance"; exit 1; }
grep -a -q -E 'last panic|^signal:' $L && ko "plantage : $(grep -a -m1 -E 'last panic|^signal:' $L | cut -c1-110)" || ok "aucun plantage"
grep -a -q '\[v1\] scene WorldMap01Galaxy demarre' $L && ok "scene de la carte demarree" || ko "carte non demarree"
grep -a -q '\[v1-carte\] camera de carte : Mario cache' $L && ok "camera de carte posee, Mario cache, ATH coupe" || ko "pas de camera de carte"
N=$(grep -a -m1 'WorldMapCamera.arc : [0-9]* cameras de zone lues' $L | sed 's/.*arc : \([0-9]*\) cameras.*/\1/')
[ -n "$N" ] && [ "$N" -ge 2 ] && ok "cameras de zone lues dans WorldMapCamera.arc ($N)" || ko "cameras de zone de WorldMapCamera.arc non lues"
# Caméra réelle, sur la dernière trace avant le choix (curseur au vaisseau) : « reelle X,Y,Z dir DX,DY,DZ ».
C=$(grep -a 'v1-carte\] camera cible .* curseur 0 ; reelle' $L | tail -1 | sed 's/.*reelle \([-0-9]*\),\([-0-9]*\),\([-0-9]*\) dir \([-0-9.]*\),\([-0-9.]*\),\([-0-9.]*\).*/\2 \5/')
awk -v h="${C%% *}" -v d="${C#* }" 'BEGIN{exit !(h>25000 && h<30000 && d>-0.66 && d<-0.56)}' \
  && ok "camera de zone 00 : hauteur ${C%% *}, direction y ${C#* } (DOL : 27627, -0.61)" || ko "camera de carte hors de la zone 00 du jeu (hauteur, direction y : ${C:-absente})"
# 12 nov. (c208, Mac charge) : la carte s'ouvrait apres 70 s et la capture de 70 s (pont du vaisseau) etait mesuree. La sonde note
# la ligne du journal a chaque capture ; on mesure la premiere capture prise entre la fin du dialogue de Lubba et le zoom du vaisseau.
LF=$(grep -a -n -m1 'dialogue de Lubba fini' $L | cut -d: -f1); LZ=$(grep -a -n -m1 'vaisseau choisi : zoom' $L | cut -d: -f1)
I=""; for t in 70 84 90 105 120 135; do f="$R/captures/$E-$t.png"; n=$(cat "$R/captures/$E-$t.lignes" 2>/dev/null)
  [ -s "$f" ] && [ -n "$n" ] && [ -n "$LF" ] && (( n > LF )) && { [ -z "$LZ" ] || (( n < LZ )); } && { I=$f; break; }; done
if [ -n "$I" ]; then
  P=$(arch -arm64 /usr/bin/python3 -I "$PU" "$I" 0.05 0.95 0.08 0.95)
  awk -v p="${P%% *}" -v c="${P#* }" 'BEGIN{exit !(p<0.6 && c!="rgb~0,0,0")}' && ok "carte dessinee (couleur dominante $P)" || ko "image d'une seule couleur ($P)"
  M=$(arch -arm64 /usr/bin/python3 -I "$MC" "$I")
  V=${${M#*violet=}%% *}; J=${${M#*jaune=}%% *}
  awk -v v="$V" 'BEGIN{exit !(v<0.03)}' && ok "Lubba a sa place sur la carte (violet $V)" || ko "Lubba au premier plan (violet $V)"
  awk -v j="$J" 'BEGIN{exit !(j>0.003 && j<0.04)}' && ok "routes et plots jaunes visibles et fins (jaune $J)" || ko "routes jaunes absentes ou trop larges (jaune $J)"
  print -r -- "mesure $(basename $I) : $M"
else ko "aucune capture de la carte entre la fin du dialogue et le zoom du vaisseau"; fi
grep -a -q '\[v1-carte\] mini MiniIslandFleetGalaxy point=1 pos -55000,2500,7000' $L && ok "mini-galaxie IslandFleet posee avec son decalage (Galaxy.bcsv)" || ko "mini-galaxie IslandFleet absente ou mal posee"
# 12 nov. (carte-ciel) : VR_GrandGalaxy, place par la zone GrandGalaxyMapZone, est cree comme ciel (Sky) et non plus pose a l'origine.
grep -a -q '\[diag-init\] VR_GrandGalaxy' $L && ! grep -a -q '\[diag-nocreator\] VR_GrandGalaxy' $L && ok "ciel VR_GrandGalaxy cree par sa zone (Sky, centre sur la camera)" || ko "ciel VR_GrandGalaxy sans createur"
# 12 nov. (carte-fondu) : fondu blanc a l'ouverture de la carte (DOL 0x804E0C80), fondu blanc avant le vaisseau (0x804F548C), rouvert au vaisseau.
awk '/fondu blanc a l.ouverture de la carte/{o=NR} /To Starship Mario/{if(o)t=NR} /fondu blanc ferme, retour au vaisseau/{if(t)f=NR} /fondu blanc ouvert au vaisseau/{if(f)v=NR} END{exit !(o&&t&&f&&v)}' $L && ok "fondus blancs carte -> vaisseau (ouverture, fermeture, reouverture)" || ko "fondus blancs absents ou dans le desordre"
grep -a -q '\[v1-carte\] Lubba : page 2 fermee' $L && grep -a -q '\[v1-carte\] dialogue de Lubba fini' $L \
  && ok "dialogue de premiere ouverture joue (2 pages, WorldMapNewsStartWorld01)" || ko "dialogue de Lubba non joue ou non fini"
awk '/\[v1-carte\] vaisseau choisi : zoom/{z=1} /\[v1-carte\] To Starship Mario/{if(z)ok=1; exit} END{exit !ok}' $L \
  && ok "A sur le vaisseau : zoom puis confirmation avant le depart (Dolphin f-p13)" || ko "depart sans confirmation, ou pas de depart"
grep -a -q '\[v1-carte\] To Starship Mario' $L && ok "vaisseau choisi sur la carte" || ko "vaisseau non choisi"
grep -a -q '\[v1\] retour de la carte au vaisseau, scenario 2' $L && ok "retour au vaisseau, scenario 2 (DOL 0x804D63F0)" || ko "retour de la carte absent ou pas au scenario 2"
# Après le retour : dernière scène démarrée = vaisseau, et Mario au sol sur le pont (y > 2000) dans une trace postérieure au retour.
awk '/retour de la carte au vaisseau/{r=1} r&&/\[v1\] scene MarioFaceShipGalaxy demarre/{v=1} v&&/\[v1-vaisseau\] image=/{n++; split($0,m,"mario="); split(m[2],c,","); split($0,s,"sol="); if(n>=2 && c[2]>2000 && s[2]+0==1) d=1} END{exit !d}' $L \
  && ok "Mario debout sur le pont apres le retour" || ko "Mario pas debout sur le pont apres le retour"
if [ "${ETAPE_AR:-1}" != 0 ]; then
  EA="etape-$B-carte-ar"
  /bin/zsh sonde-vaisseau.sh $B $EA 400 "" PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU_SCENARIO=2 PETARI_V1_PANNEAU_TP=600 "PETARI_V1_CARTE=${LA}600:A;640:A;2500:A;2540:A" > "$R/$EA.sortie" 2>&1
  LA=$R/$EA/stderr.log
  if [ -s "$LA" ]; then
    NA=$(awk '/\[v1-carte\] To Starship Mario/{t=1} t&&/\[v1\] scene MarioFaceShipGalaxy demarre/{n++; t=0} END{print n+0}' $LA)
    PA=$(grep -a -m1 -E 'Reader overrun|^signal:' $LA | cut -c1-110)
    [ -z "$PA" ] && ok "allers-retours sans plantage ($NA)" || ko "plantage pendant les allers-retours apres $NA reussis : $PA"
    # Lubba hors de sa conversation (lubba-carte.patch.py, Dolphin ref/h3) : caché aux ouvertures suivantes de la carte.
    grep -a -q '\[v1-carte\] ouverture : camera de zone' $LA && { grep -a -q '\[v1-carte\] Lubba cache hors de sa conversation' $LA \
      && ok "Lubba cache hors de sa conversation (Dolphin : absent de la carte apres le dialogue)" || ko "Lubba reste sur la carte hors de sa conversation"; }
    [ "$NA" -ge "${ETAPE_AR_MIN:-8}" ] && ok "allers-retours enchaines ($NA, minimum ${ETAPE_AR_MIN:-8})" || ko "trop peu d'allers-retours ($NA, minimum ${ETAPE_AR_MIN:-8})"
  else ko "jeu des allers-retours non lance ($(tail -1 "$R/$EA.sortie" 2>/dev/null))"; fi
fi
exit $S
