#!/bin/zsh
# parcours-v1.sh BUILD : étapes V1 en série sur claude-run (adapté de claude-v1/tools/parcours-v1.sh du 4 novembre 23:23, plus dialogues et information ; prologue et passages ajoutés le 7 novembre). FAIL sur plantage, panique ou critère absent. Une étape non testée bloque.
# Version à groupes (8 novembre) : PARCOURS_V1_GROUPES="socle fichiers ..." ne joue que ces groupes ; vide = tous.
# Groupes : socle (titre, création, étoile -> vaisseau, diagnostic), fichiers, vaisseau, carte, scenario, messages, information, prologue, sons, boucle.
# Le socle est toujours joué : la création de fichier (p-creer) sert aux autres groupes.
# Copie générée par parcours-v1-parallele.sh depuis parcours-v1-groupes.sh : NE PAS ÉDITER (refaire avec --fabriquer).
# PARCOURS_SANS_SOCLE=1 saute le socle ; PARCOURS_CHAINE_MOTIFS limite garde() aux dossiers de la chaîne.
garde_ok() { [[ -z $PARCOURS_CHAINE_MOTIFS ]] && return 0; local m; for m in ${=PARCOURS_CHAINE_MOTIFS}; do [[ $1 == ${~m} ]] && return 0; done; return 1; }
veut0() { [[ -z "$PARCOURS_V1_GROUPES" || $1 == socle || " $PARCOURS_V1_GROUPES " == *" $1 "* ]]; }
veut() { [[ $1 == socle && $PARCOURS_SANS_SOCLE == 1 ]] && return 1; veut0 "$@"; }
V="$HOME/Library/Application Support/galaxy2-lab/claude-v1"; R="$HOME/Library/Application Support/galaxy2-lab/claude-run"; cd "$R"; B=$1; S=0
SK="PETARI_DIAG_SKIP=$(cat skip.txt)"
lancev() { local b=$1 e=$2 l=$3; shift 3; rm -rf "$R/$e"; /bin/zsh jeton.sh /bin/zsh run.sh "$e" "$R/build/$b/Petari.app" $l PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 "$@" >/dev/null 2>&1; }
bilan() { # nom critère dossier
  local e=$R/$3/stderr.log
  if grep -a -qE 'last panic|^signal:' "$e"; then echo "FAIL $1 : $(grep -a -m1 -E 'last panic|^signal:' "$e" | cut -c1-110)"; S=1
  elif grep -a -qE "$2" "$e"; then echo "PASS $1"; else echo "FAIL $1 : critère absent ($2)"; S=1; fi; }
garde() { # entre deux étapes : runs jugés à la Corbeille (sauf p-creer, encore lu), arrêt sous 25 Go libres
  # 8 novembre (accord de Nicolas) : runs jugés supprimés, journal gardé compressé dans preuves/parcours-BUILD.
  local T=$R/preuves/parcours-$B; mkdir -p $T; local d
  for d in $R/p-*(N/) $R/etape-*(N/); do [[ ${d:t} == p-creer ]] && continue
    garde_ok "${d:t}" || continue
    [ -f "$d/stderr.log" ] && gzip -c "$d/stderr.log" > $T/${d:t}-$RANDOM.log.gz; rm -rf "$d"; done
  local f=$(df -g / | tail -1 | awk '{print $4}'); [ "$f" -lt 25 ] && { echo "ARRET disque : $f Go libres"; exit 2; }; true; }
if veut socle; then
  lancev $B p-titre 70 "$SK" 'PETARI_V1_TOUCHES=1500:AB' >/dev/null
  bilan "etape2 logo -> titre -> ecran de fichiers" 'milestone\] FileSelector.FileSelect' p-titre
  TC='PETARI_V1_TOUCHES=1500:AB;2400:A;3000:A;3600:A;4200:A;5200:A;6700:A;7200:A'; QC='PETARI_V1_POINTEUR=1900:-0.47,0.3;2700:0.28,0.6;3300:-0.56,-0.39;3900:0.28,0.6;4900:0.515,0.77;6200:0,0.1'
  lancev $B p-creer 175 "$SK" "$TC" "$QC" >/dev/null
  bilan "etape3 creation de fichier" 'milestone\] FileSelector.DemoStartWait' p-creer
  G=$R/p-creer/user/NAND/title/00010000/53423445/data/GameData.bin
  if [ -s "$G" ]; then echo "PASS etape3 GameData.bin ecrit ($(stat -f %z "$G") o)"; else echo "FAIL etape3 GameData.bin absent"; S=1; fi
  bilan "etape4 fichier -> Start -> niveau" 'diag-stat\] tick=[0-9]{3}' p-creer
fi
if veut fichiers; then
  # Relance sur le fichier écrit : la planète 5 doit ouvrir le fichier, sans repasser par la création.
  garde
  rm -rf $R/p-relu; mkdir -p $R/p-relu; cp -R $R/p-creer/user $R/p-relu/user
  TR='PETARI_V1_TOUCHES=1500:AB;2400:A'; QR='PETARI_V1_POINTEUR=1900:-0.47,0.3'
  /bin/zsh jeton.sh /bin/zsh run.sh p-relu "$R/build/$B/Petari.app" 70 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 "$SK" "$TR" "$QR" >/dev/null 2>&1
  bilan "etape3 relecture du fichier" 'milestone\] FileSelector.FileConfirm' p-relu
  if grep -a -q 'milestone\] FileSelector.Create' $R/p-relu/stderr.log; then echo "FAIL etape3 relecture : fichier vu comme neuf"; S=1; else echo "PASS etape3 relecture : fichier reconnu"; fi
fi
if veut socle; then
  # Étape 5 : fichier, étoile choisie, boss en coups simulés, étoile, sauvegarde, vaisseau.
  garde
  lancev $B p-etoile 300 PETARI_DIAG_SKIP=Tico "$TC" "$QC" PETARI_DIAG_BOSS_AUTO=1 "PETARI_DIAG_TP=400:-14755,-6337,-39110" "PETARI_DIAG_TP_LOOP=4300:-14711,-4993,-40176" >/dev/null
  bilan "etape5 etoile prise" 'milestone\] PowerStar.Get' p-etoile
  bilan "etape5 sauvegarde de la partie" '\[v1\] sauvegarde de la partie en cours' p-etoile
  bilan "etape5 vaisseau demarre" '\[v1\] scene MarioFaceShipGalaxy demarre' p-etoile
  bilan "etape5 musique du choix d'etoile (DOL : EV_DEPART01 a 0 ou 1 etoile)" "\\[audio-v1\\] choix d'etoile etoiles=[01] musique=BGM_SMG2_EV_DEPART01" p-etoile
  bilan "etape5 jingle de l'etoile SE_SY_STAR_GET_JINGLE" '\[audio-v1\] SE_SY_STAR_GET_JINGLE' p-etoile
  if arch -arm64 /usr/bin/python3 -I "$HOME/Library/Application Support/galaxy2-lab/claude-sauve/tools/verifier.py" etoile $R/p-etoile/user/NAND/title/00010000/53423445/data/GameData.bin user1 IslandFleetGalaxy 1 >/dev/null 2>&1; then echo "PASS etape5 etoile dans GameData.bin"; else echo "FAIL etape5 etoile absente de GameData.bin"; S=1; fi
fi
if veut vaisseau; then
  # Étape 6 : saut de test vers le vaisseau, Mario doit tenir debout à son départ (y proche de 1170, sans chute).
  garde
  lancev $B p-vaisseau 90 PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU=600 >/dev/null
  bilan "etape6 vaisseau demarre" '\[v1\] scene MarioFaceShipGalaxy demarre' p-vaisseau
  if grep -a '\[v1-vaisseau\]' $R/p-vaisseau/stderr.log | tail -5 | awk -F'mario=' '{split($2,c,","); if (c[2]<1100 || c[2]>1250) bad=1; n++} END {exit !(n>=3 && !bad)}'; then echo "PASS etape6 Mario debout au vaisseau"; else echo "FAIL etape6 Mario debout au vaisseau : $(grep -a '\[v1-vaisseau\]' $R/p-vaisseau/stderr.log | tail -1)"; S=1; fi
  garde
fi
if veut vaisseau; then
  VAISSEAU_RUN=$R /bin/zsh "$HOME/Library/Application Support/galaxy2-lab/claude-vaisseau/etape-vaisseau.sh" $B || S=1
  garde
fi
if veut vaisseau; then
  /bin/zsh "$HOME/Library/Application Support/galaxy2-lab/claude-transfo/tools/parcours-transfo.sh" $B $R || S=1
  garde
fi
if veut carte; then
  CARTE_RUN=$R /bin/zsh "$R/etape-carte-routes.sh" $B || S=1  # 11 nov., carte-monde : appuis A sur Lubba (c208)
  /bin/zsh "$R/etape-carte-v1.sh" $B || S=1  # carte dessinée (cap-v1) puis carte -> vaisseau -> retour, Mario debout
  garde
fi
if veut scenario; then
  lancev $B p-saut 110 "$SK" PETARI_V1_SAUT=600 >/dev/null
  bilan "etape4 FileSelect -> niveau, scene detruite" 'diag-stat\] tick=[0-9]{4}' p-saut
  if grep -a -q 'depart vers le niveau' $R/p-saut/stderr.log; then echo "PASS etape4 depart demande"; else echo "FAIL etape4 depart demande"; S=1; fi
fi
if veut socle; then
  # Non-régression : sans PETARI_V1, aucun chemin V1.
  garde
  rm -rf p-diag; /bin/zsh jeton.sh /bin/zsh run.sh p-diag "$R/build/$B/Petari.app" 70 PETARI_DIAG_PLACEMENT=1 "$SK" >/dev/null 2>&1
  bilan "diagnostic sans PETARI_V1" 'diag-stat\] tick=' p-diag
  if grep -a -q '\[v1\]' $R/p-diag/stderr.log; then echo "FAIL diagnostic : chemin V1 emprunte"; S=1; else echo "PASS diagnostic : aucun chemin V1"; fi
  garde
fi
if veut scenario; then
  SCENARIO_RUN=$R /bin/zsh "$HOME/Library/Application Support/galaxy2-lab/claude-scenario/etape-scenario.sh" $B || S=1
  garde
fi
if veut fichiers; then
  /bin/zsh "$R/etape-fichiers-v1.sh" $B "$R/p-creer/user" || S=1
  garde
fi
if veut vaisseau; then
  SCENARIO2_RUN=$R /bin/zsh "$HOME/Library/Application Support/galaxy2-lab/claude-v1/etape8/etape-scenario2.sh" $B "$R/build" || S=1
  garde
fi
if veut messages; then
  /bin/zsh "$HOME/Library/Application Support/galaxy2-lab/claude-transfo/tools/parcours-personnages.sh" $B "$R" || S=1
  garde
fi
if veut messages; then
  /bin/zsh "$HOME/Library/Application Support/galaxy2-lab/claude-transfo/tools/parcours-dialogues.sh" $B "$R" || S=1
  garde
fi
if veut information; then
  /bin/zsh "$HOME/Library/Application Support/galaxy2-lab/claude-transfo/tools/parcours-information.sh" $B "$R" || S=1
  garde
fi
if veut prologue; then
  /bin/zsh "$R/etape-prologue-v1.sh" $B || S=1
  /bin/zsh "$R/etape-passage-v1.sh" $B "$R" || S=1  # 10 nov., port-messages : rencontre du Luma, livre -> village
  /bin/zsh "$R/etape-village-v1.sh" $B || S=1  # lot P5 (prologue-village)
  /bin/zsh "$R/etape-koopa-v1.sh" $B "$R" || S=1  # P4 partie 2, MeetKoopa (port-messages)
  /bin/zsh "$R/etape-lanceur-v1.sh" $B "$R" || S=1  # P4, démo du lanceur RideSpinDriver (port-messages)
  garde
fi
if veut vaisseau; then
  # Vaisseau, scénario 2 (8 novembre) : le noyau de la planète est un objet de décor (MapObj), plus un PlanetMap qui couvrait la
  # place ChangeRoom d'un disque noir (capture de Nicolas sur c186 ; preuve visuelle claude-run/captures/sv5-c187-46.png contre dv1/n1.png).
  lancev $B p-vaisseau2 75 "$SK" PETARI_V1_VAISSEAU=600 PETARI_V1_VAISSEAU_SCENARIO=2 >/dev/null
  bilan "vaisseau 2 demarre" '\[v1\] scene MarioFaceShipGalaxy demarre' p-vaisseau2
  bilan "vaisseau 2 noyau en objet de decor" '\[v1-noyau\] MarioFaceShipPlanetCore cree en objet de decor \(MapObj\)' p-vaisseau2
  bilan "vaisseau 2 place ChangeRoom creee" '\[v1-changeroom\] cree en' p-vaisseau2
  # Caméra du vaisseau (8 novembre) : fin de la caméra de départ comme après la démo d'arrivée (MarioFaceEndStartPosCameraSetter, DOL
  # 0x801367E0), puis zones de caméra du pont (v1-camera, lot v9w). Preuve visuelle : captures ar5-c188t5-a16 et sv9-c188t4-62 contre dv1/t6.
  bilan "vaisseau 2 fin de la camera de depart" '\[v1-camera-depart\] fin de la camera de depart .* et remise a zero' p-vaisseau2
  bilan "vaisseau 2 zones de camera du pont" '\[v1-camera\] zone CameraArea creee, camera 1, zone 1' p-vaisseau2
  /bin/zsh "$R/etape-pnj-v1.sh" $B "$R" || S=1  # banque et facteur (claude-pnj)
  /bin/zsh "$R/etape-pnj13.sh" $B "$R" || S=1  # 13 personnages du vaisseau (claude-pnj)
  /bin/zsh "$R/etape-rosetta-banque-v1.sh" $B "$R" || S=1  # 11 nov., pnj : Rosetta muette cote Luma, banque au sol, Mario saute
  garde
fi
if veut vaisseau; then
  PASSAGES_RUN=$R /bin/zsh "$V/etape8/arrete/etape-passages-2.sh" $B "$R/build" || S=1  # v2 de cap-v1 : signale la fenetre reprise
  garde
fi
if veut sons; then
  /bin/zsh "$R/etape-sons-v1.sh" $B || S=1
  /bin/zsh "$R/etape-micro-v1.sh" $B || S=1  # sons8 (session audio, 8 novembre)
  /bin/zsh "$R/etape-sons-musique-v1.sh" $B || S=1  # sons avec la musique (session audio)
  /bin/zsh "$R/etape-sons-couche-v2.sh" $B || S=1  # 11 nov., audio : couche son des zones (couche-son, couche-son2), bloquante
  /bin/zsh "$R/etape-sons-lettre-v1.sh" $B || S=1  # 11 nov., audio : voix de la lettre de Peach (lettre-son), bloquante
  /bin/zsh "$R/etape-sons-panneau-v1.sh" $B || S=1  # 11 nov., audio : sons de la plaque du panneau de la carte (panneau-son), bloquante
  /bin/zsh "$R/etape-sons-voix-v1.sh" $B || S=1  # 12 nov., audio : volume des musiques et sons de demo (voix-son), bloquante
  garde
fi
if veut boucle; then
  BOUCLE_RUN=$R /bin/zsh "$R/etape-boucle-routes.sh" $B "$R/build" || S=1  # 11 nov., carte-monde : appuis A sur Lubba, P1 (c208)
  garde
fi
exit $S
