#!/bin/zsh
# Parcours automatique d'un build, STRICTEMENT EN SÉRIE : trois runs courts (balade, mort, boss), sans souris, jamais plus d'un jeu
# à la fois de ce script, chaque run passant par claude-run/jeton.sh (au plus 2 jeux sur le Mac, toutes sessions confondues).
# Usage : parcours.sh BUILD          (ex. c144)
# Sortie : une ligne PASS / FAIL / NON TESTÉ par étape, dans claude-fidelite/parcours/parcours-BUILD.txt et à l'écran.
# Code de retour : 0 seulement si toutes les étapes sont PASS.
# Variables : PARCOURS_GROUPES (liste, pour n'en rejouer que certains : balade tir mort mort2 cristal boss).
# Une étape échoue sur : plantage natif (signal), OSPanic (« last panic »), rapport .ips neuf de ce build, images qui n'avancent plus
# (aucune ligne [diag-stat] neuve pendant 90 s), sortie du processus sans critère, délai dépassé.
# NON TESTÉ : le build ne contient pas le crochet de test exigé (chaîne absente du binaire). Ne tue que le pid lancé par ce script.
BASE="$HOME/Library/Application Support/galaxy2-lab"; RUN="$BASE/claude-run"; BUILDS="${PARCOURS_BUILDS:-$RUN/build}"; PAR="$BASE/claude-fidelite/parcours"
GROUPES=(${=PARCOURS_GROUPES:-balade tir mort mort2 cristal tico morttico etoile_tot teleporteur kuribo_mario kuribo_starbit kuribo_ennemi cristalll boss})

# Un groupe = un run. ENVS ; MAXTICK (image de la scène où l’étape doit être atteinte ; plafond mural de 900 s) ; ETAPES (dans l'ordre où elles arrivent).
conf() {
  ENVS=("PETARI_DIAG_SKIP=Tico")
  case "$1" in
    balade)  MAXTICK=3700; ETAPES=(depart piece starbit tuyau takobo fleur)
             # TP : pièce id 87 ; Star Bits ; au-dessus du tuyau 165 (sortie par 166) ; Takobo id 90 ; LiftFlower id 157 en dernier (Mario y reste coincé)
             ENVS+=("PETARI_DIAG_TP=500:-26598,-5930,-19042;1000:-25100,-5850,-18800;1500:-27081,-5800,-21168;2300:-24479,-6450,-39597;3000:1875,-7200,-19157"
                    "PETARI_DIAG_POINTER=balayage") ;;    # visée seule, sans tir simulé : le ramassage se prouve par le compteur
    tir)     MAXTICK=1400; ETAPES=(tir)
             ENVS+=("PETARI_DIAG_POINTER=balayage" "PETARI_DIAG_TIR=1") ;;
    mort)    MAXTICK=3300; ETAPES=(mort)
             ENVS+=("PETARI_DIAG_OBJ_AUTO=1" "PETARI_DIAG_TP=600:-24850,-8450,-40050;2600:6033,-12528,-28148") ;;   # mât n°3, puis DeathArea
    mort2)   MAXTICK=2600; ETAPES=(mort2)
             ENVS+=("PETARI_DIAG_MORT=1500") ;;                       # mort par MR::forceKillPlayerByAbyss, sans téléportation ni mât
    cristal) MAXTICK=2600; ETAPES=(cristal)
             ENVS+=("PETARI_DIAG_CRISTAL=1" "PETARI_DIAG_TP=900:-28050,-6450,-20124;1500:-28050,-6650,-20124") ;;   # CrystalCageOpa à pièces : approche (le bloc se brise), puis Mario posé à l'emplacement du bloc brisé pour ramasser
    tico)    MAXTICK=3200; ETAPES=(tico)       # Tico GARDÉS ; A simulé toutes les 40 images ; Mario posé à portée (limite de 350) du Tico id 203
             ENVS=("PETARI_DIAG_A=40" "PETARI_DIAG_TP=900:-25242,-4900,-20050") ;;
    morttico) MAXTICK=3400; ETAPES=(morttico)   # comme « mort », Tico gardés, dialogues d'ouverture passés par A simulé
             ENVS=("PETARI_DIAG_A=1" "PETARI_DIAG_OBJ_AUTO=1" "PETARI_DIAG_TP=600:-24850,-8450,-40050;2600:6033,-12528,-28148") ;;
    etoile_tot) MAXTICK=3600; ETAPES=(etoile_tot)  # TEST NÉGATIF : Mario maintenu sur l'étoile (-25789,-5084,-21282) ; aucune étoile prise avant le boss (scénario 1)
             ENVS+=("PETARI_DIAG_TP_LOOP=900:-25789,-5084,-21282") ;;
    teleporteur) MAXTICK=5400; ETAPES=(teleporteur)  # le Porter emmène Mario à l'îlot ; les Kuribo de l'îlot ne doivent pas faire planter
             ENVS+=("PETARI_DIAG_TP=900:4986,-5900,-22871" "PETARI_DIAG_PORTER=1") ;;
    # Contacts Kuribo : un run par scénario (une mort de Mario relance la scène, trois morts de suite font le Game Over, qui panique : jamais
    # trois scénarios dans un même run). L'image atteinte se lit sur le MAXIMUM vu dans tout le journal, les relances remettent le compteur à 0.
    kuribo_mario) MAXTICK=1800; ETAPES=(kuribo_mario)    # Mario au sol contre le Kuribo id 100 (-24480,-6730,-20091)
             ENVS+=("PETARI_DIAG_TP=900:-24480,-6690,-19930") ;;
    kuribo_starbit) MAXTICK=1800; ETAPES=(kuribo_starbit) # idem, visée et tir simulés : les Star Bits tirés rencontrent le Kuribo
             ENVS+=("PETARI_DIAG_POINTER=balayage" "PETARI_DIAG_TIR=1" "PETARI_DIAG_TP=900:-24480,-6690,-19930") ;;
    kuribo_ennemi) MAXTICK=2400; ETAPES=(kuribo_ennemi)  # Mario près de (-24567,-7021,-20470) : endroit du plantage de Nicolas (Kuribo contre un autre ennemi)
             ENVS+=("PETARI_DIAG_TP=900:-24567,-6900,-20470") ;;
    cristalll) MAXTICK=2800; ETAPES=(cristalll)   # grand bloc CrystalCageOpaLL (zone 6, id 160, -25890,-7580,-20340, Tico 206 dedans) : Mario à environ 400 du centre, vrai coup de toupie
             ENVS+=("PETARI_DIAG_TOUPIE=150" "PETARI_DIAG_TP=900:-25490,-7480,-20340") ;;
    boss)    MAXTICK=6800; ETAPES=(boss)
             # Mario près du boss dès le tick 400 ; au tick 4300 il est maintenu sur l'étoile (PETARI_DIAG_TP_LOOP), comme les essais de sortie
             ENVS+=("PETARI_DIAG_BOSS_AUTO=1" "PETARI_DIAG_TP=400:-14755,-6337,-39110" "PETARI_DIAG_TP_LOOP=4300:-14711,-4993,-40176") ;;
  esac
}
requis() {  # chaînes du binaire exigées par une étape
  case "$1" in starbit) echo "PETARI_DIAG_POINTER" ;; tir) echo "PETARI_DIAG_POINTER PETARI_DIAG_TIR" ;; mort) echo "PETARI_DIAG_OBJ_AUTO" ;; mort2) echo "PETARI_DIAG_MORT relance, depart" ;; tico) echo "PETARI_DIAG_A msg-open" ;; morttico) echo "PETARI_DIAG_A PETARI_DIAG_OBJ_AUTO" ;; etoile_tot) echo "PETARI_DIAG_TP_LOOP" ;; teleporteur) echo "PETARI_DIAG_PORTER" ;; kuribo_starbit) echo "PETARI_DIAG_POINTER PETARI_DIAG_TIR" ;; cristalll) echo "PETARI_DIAG_TOUPIE" ;; cristal) echo "PETARI_DIAG_CRISTAL" ;; boss) echo "PETARI_DIAG_BOSS_AUTO PETARI_DIAG_TP_LOOP" ;; esac
}
maxtick() { grep -a '\[diag-stat\]' "$1" | sed -E 's/.*tick=([0-9]+).*/\1/' | sort -n | tail -1 | grep -E '^[0-9]+$' || echo 0; }
# Critère : lit stderr ($2), affiche la preuve et retourne 0 si l'étape $1 est atteinte.
critere() {
  local e="$1" f="$2"
  case "$e" in
    depart)  grep -a -q '\[diag-done\] ScenarioStarter' "$f" && grep -a -q '\[diag-stat\] tick=600 ' "$f" && echo "vol d'introduction créé, tick 600 atteint" ;;
    piece)   grep -a -m1 -E '\[diag-stat\].* pieces=[1-9]' "$f" | sed -E 's/\[diag-stat\] //' | cut -c1-80 ;;
    # ramassage : le compteur doit MONTER d'au moins 3 (pas seulement une visée) ; [diag-stat] est relevé une fois par seconde
    starbit) grep -a '\[diag-stat\]' "$f" | sed -E 's/.*tick=([0-9]+).* starbits=([0-9]+).*/\1 \2/' | awk 'NR==1{m=$2} {if($2>mx)mx=$2} END{if(mx-m>=3)print "compteur de Star Bits "m" -> "mx}' ;;
    # tir simulé : visée réussie (vises >= 1) et au moins 900 images sans plantage ; ne prouve PAS le ramassage
    tir)     grep -a -q '\[diag-pointer\] tests=[0-9]* vises=[1-9]' "$f" && grep -a -q '\[diag-stat\] tick=900 ' "$f" && echo "visée + tir simulé : $(grep -a '\[diag-pointer\]' "$f" | tail -1 | sed 's/\[diag-pointer\] //'), tick 900 atteint" ;;
    fleur)   grep -a -m1 '\[diag-lift\] haut' "$f" | sed 's/^/LiftFlower : /' ;;
    takobo)  grep -a -m1 '\[diag-takobo\] tir' "$f" | sed 's/^/Takobo : /' ;;
    tuyau)   grep -a -q '\[audio-bgm\] start' "$f" && awk '/\[diag-stat\]/{for(i=1;i<=NF;i++)if($i~/^mario=/){split(substr($i,7),p,",");
               if(p[2]<-6600&&p[1]<-27150&&p[1]>-27350&&p[3]>-21100&&p[3]<-20900){print "sortie du tuyau en "substr($i,7)", musique active";f=1;exit}}}END{exit !f}' "$f" ;;
    mort)    awk '/\[diag-restart\] relance/{r=1;next} r&&/\[diag-stat\] tick=(1|3) /{for(i=1;i<=NF;i++)if($i~/^mario=/){split(substr($i,7),p,",");
               dx=p[1]+23175;dy=p[2]+7737;dz=p[3]+40179;if(dx*dx+dy*dy+dz*dz<3600){print "reprise au mât n°3 en "substr($i,7);f=1;exit}}}END{exit !f}' "$f" ;;
    mort2)   awk '/\[diag-restart\] relance/{r=1;next} r&&/\[diag-stat\] tick=(1|3) /{for(i=1;i<=NF;i++)if($i~/^mario=/){split(substr($i,7),p,",");
               dx=p[1]+27140;dy=p[2]+5860;dz=p[3]+19320;if(dx*dx+dy*dy+dz*dz<10000){print "mort sans téléportation, reprise au départ en "substr($i,7);f=1;exit}}}END{exit !f}' "$f" ;;
    # le compteur de pièces doit MONTER après le bris (au-dessus de sa valeur au moment du bris), pas seulement être non nul
    cristal) awk '/\[diag-stat\]/{for(i=1;i<=NF;i++)if($i~/^pieces=/)n=substr($i,8)+0; if(c)last=n; else avant=n} /\[diag-crystal\] casse/{c=1;avant0=avant}
               c&&/\[diag-stat\]/&&n>avant0{print "bloc brisé, pièces "avant0" -> "n;f=1;exit} END{exit !f}' "$f" ;;
    # le vrai dialogue du Tico 203 s'ouvre puis se ferme : « [msg-open] label=Tico000 index=-1 » (fin de flux) PUIS retour à demo=0.
    # Le couple demo=1 -> demo=0 seul ne suffit pas : il englobe le dialogue d'ouverture (image 360) et le raccourci G1 qui tue le Tico 99.
    tico)    awk '/\[msg-open\] label=Tico000 index=-1/{o=1;next} o&&/\[diag-stat\]/{for(i=1;i<=NF;i++)if($i=="demo=0"){print "dialogue Tico000 ouvert puis fermé, demo=0 repris ("$2")";f=1;exit}} END{exit !f}' "$f" ;;
    morttico) awk '/\[diag-restart\] relance/{r=1;next} r&&/\[diag-stat\] tick=(1|3) /{for(i=1;i<=NF;i++)if($i~/^mario=/){split(substr($i,7),p,",");
               dx=p[1]+23175;dy=p[2]+7737;dz=p[3]+40179;if(dx*dx+dy*dy+dz*dz<3600){print "Tico gardés, mort puis reprise au mât n°3 en "substr($i,7);f=1;exit}}}END{exit !f}' "$f" ;;
    # négatif : l'étoile verte 4 est cachée (DOL 0x8035BB60 : tuée tant que 120 étoiles ne sont pas prises) et AUCUNE prise pendant 2400 images
    etoile_tot) grep -a -q '\[diag-event\] etoile verte 4 cachee' "$f" && ! grep -a -q '\[milestone\] PowerStar.Get' "$f" && \
               [ "$(grep -a '\[diag-stat\]' "$f" | tail -1 | sed -E 's/.*tick=([0-9]+).*/\1/')" -ge 2400 ] 2>/dev/null && echo "étoile cachée, aucune prise pendant 2400 images" ;;
    # Trajet complet du porteur (0x802D8AD0-0x802D92E0), dans l'ordre : élan aller (Mario lié), Mario sur l'îlot (y proche de -11600)
    # au moins 1100 images (minuteur de 1200 du placement), élan retour, Mario de nouveau sur le porteur (y entre -6200 et -5950),
    # « PetitPorter retour », puis 600 images sans panique. Ancien critère (1800 images sur l'îlot) impossible dans le vrai jeu.
    teleporteur) grep -a '\[diag-obj\] PetitPorter \(elan aller\|elan retour\|retour\)\|\[diag-stat\]' "$f" | awk '
               /PetitPorter elan aller/{if(!s)s=1;next}
               /PetitPorter elan retour/{if(s==1&&b-a>=1100)s=2;next}
               /PetitPorter retour/{if(s==2&&c)s=3;next}
               /\[diag-stat\]/{t=$0;sub(/.*tick=/,"",t);sub(/ .*/,"",t);t+=0;y="";for(i=1;i<=NF;i++)if($i~/^mario=/){split(substr($i,7),p,",");y=p[2]+0;pos=substr($i,7)}
                 if(s==1&&y>-11750&&y<-11450){if(!a){a=t;ilot=pos}b=t}
                 if(s==2&&y>-6200&&y<-5950)c=1
                 if(s==3){if(!r)r=t; if(t-r>=600){print "elan aller, ilot en "ilot" pendant "b-a" images, elan retour, Mario sur le porteur en "pos", 600 images sans panique";f=1;exit}}}
               END{exit !f}' ;;
    # Contacts Kuribo (plantage de Nicolas du 3 novembre : « REFUSED ... non-Mario enemy/NPC contact »). Échec : panique ou REFUSED.
    # « [diag-kuribo] interaction non prevue » (code G1 suivi) n'est PAS un échec ; elle sert de preuve de contact. kuribo_ennemi l'EXIGE (au moins une).
    kuribo_mario)   [ "$(maxtick "$f")" -ge 1500 ] && echo "Kuribo contre Mario : image $(maxtick "$f") sans panique ni REFUSED ($(grep -a -c 'diag-kuribo\] interaction non prevue' "$f") interactions G1 non prévues)" ;;
    kuribo_starbit) [ "$(maxtick "$f")" -ge 1500 ] && echo "Kuribo contre Star Bit tiré : image $(maxtick "$f") sans panique ni REFUSED ($(grep -a -c 'diag-kuribo\] interaction non prevue' "$f") interactions G1 non prévues)" ;;
    kuribo_ennemi)  K=$(grep -a -c 'diag-kuribo\] interaction non prevue' "$f"); [ "$K" -ge 1 ] && [ "$(maxtick "$f")" -ge 1500 ] && echo "Kuribo contre un autre ennemi : $K interactions G1 non prévues, sans panique ni REFUSED, image $(maxtick "$f")" ;;
    # un SEUL vrai coup de toupie (PETARI_DIAG_TOUPIE, pas PETARI_DIAG_CRISTAL qui force le message) brise le grand bloc ; le bris suit le coup, sans panique
    cristalll) grep -a -m1 '\[diag-crystal\] casse' "$f" | sed 's/^/grand bloc brisé au coup de toupie : /' ;;
    boss)    grep -a -m1 'diag-clear\] changement de scene' "$f" | sed 's/^/fin de niveau : /' ;;
  esac
}

interdit() {   # événement qui fait échouer l'étape sur-le-champ ; affiche la raison
  case "$1" in
    etoile_tot) grep -a -m1 '\[milestone\] PowerStar.Get' "$2" | sed 's/^/étoile prise avant le boss : /' ;;
    kuribo_*)   grep -a -m1 'native-original-kuribo\] REFUSED' "$2" | cut -c1-200 | sed 's/^/contact refusé : /' ;;
  esac
}

# --- Un groupe (mode interne) : écrit OUT/ETAPE.res pour chaque étape ---
if [[ "$1" == "--groupe" ]]; then
  G="$2"; BUILD="$3"; OUT="$4"; conf "$G"
  APP="$BUILDS/$BUILD/Petari.app"; BIN="$APP/Contents/MacOS/Petari"; R="$OUT/$G"; mkdir -p "$R/user" "$R/tmp"
  res() { print -r -- "$2|$3" > "$OUT/$1.res"; }
  [ -x "$BIN" ] || { for e in $ETAPES; do res $e FAIL "build introuvable : $BIN"; done; exit 0; }
  A_FAIRE=()
  for e in $ETAPES; do ok=1; for s in $(requis $e); do grep -a -q "$s" "$BIN" || { res $e "NON TESTÉ" "le build ne contient pas le crochet $s"; ok=0; break; }; done; [ $ok = 1 ] && A_FAIRE+=($e); done
  [ ${#A_FAIRE} -gt 0 ] || exit 0
  cp "$RUN/controls.txt" "$R/user/"; { [ -d "$RUN/cache-base" ] && cp -c -R "$RUN/cache-base" "$R/cache" || mkdir -p "$R/cache"; }; : > "$R/debut"
  ENV=(); for v in "${ENVS[@]}"; do ENV+=("$v"); done
  "$RUN/jeton.sh" /usr/bin/env -i HOME="$HOME" USER=nico LOGNAME=nico LANG=C.UTF-8 LC_ALL=C.UTF-8 LC_CTYPE=C.UTF-8 \
    PATH=/usr/bin:/bin:/usr/sbin:/sbin TMPDIR="$R/tmp/" __CF_USER_TEXT_ENCODING=0x1F5:0x0:0x0 PETARI_AUDIO_DIAG=1 PETARI_CACHE_DIR="$R/cache" \
    PETARI_HANG_SAMPLE=0 PETARI_MODS=none PETARI_NATIVE_MARIO_FIXTURE=1 PETARI_NATIVE_ORIGINAL_STAGE_COMPOSITION=1 \
    PETARI_PIPELINE_GLOBAL_PRECOMPILE=0 PETARI_SMOKE_BACKGROUND=0 PETARI_SMOKE_HANG_SAMPLE=0 PETARI_TRACE_BOOT=1 \
    SDL_AUDIO_DRIVER=disk SDL_AUDIO_DISK_OUTPUT_FILE=/dev/null PETARI_DIAG_PLACEMENT=1 "PETARI_DIAG_SKIP=$(cat "$RUN/skip.txt")" "${ENV[@]}" \
    /usr/bin/arch -arm64 "$BIN" --disc "$RUN/disc" --user "$R/user" > /dev/null 2> "$R/stderr.log" &   # stdout et audio vont vers /dev/null : aucune étape n'en a besoin
  JPID=$!
  # attend la place (jeton) puis le processus du jeu : seul pid que ce script tuera
  # attente de place bornée (PARCOURS_ATTENTE_JETON, 1800 s par défaut) ; à l'abandon, jeton.sh est tué avec son éventuel jeu (test_parcours_jeton.sh)
  ATT=${PARCOURS_ATTENTE_JETON:-1800}; PID=""; T0=$SECONDS
  while [ $((SECONDS-T0)) -lt $ATT ]; do
    sleep 1; kill -0 $JPID 2>/dev/null || break
    for p in $(pgrep -f -- "MacOS/Petari --disc .* --user $R/user"); do [[ "$(ps -o comm= -p $p 2>/dev/null)" == */MacOS/Petari ]] && PID=$p; done
    [ -n "$PID" ] && break
  done
  if [ -z "$PID" ]; then
    if kill -0 $JPID 2>/dev/null; then WHY="pas de place de jeu (jeton) après $ATT s, jeu jamais lancé"; else WHY="le jeu n'a pas démarré (lancement)"; fi
    kill $JPID 2>/dev/null; wait $JPID 2>/dev/null
    for p in $(pgrep -f -- "MacOS/Petari --disc .* --user $R/user"); do kill -9 $p 2>/dev/null; done
    for e in $A_FAIRE; do res $e FAIL "$WHY"; done; exit 0
  fi
  ERR="$R/stderr.log"; DEBUT=$SECONDS; NB=0; VU=$SECONDS; FIN=""; PREUVE=""; RESTE=($A_FAIRE)
  while [ ${#RESTE} -gt 0 ]; do
    sleep 2
    # étapes atteintes (dans l'ordre)
    NEUF=(); for e in $RESTE; do X=$(interdit $e "$ERR"); if [ -n "$X" ]; then res $e FAIL "$X ($((SECONDS-DEBUT)) s)"; continue; fi; P=$(critere $e "$ERR"); if [ -n "$P" ]; then res $e PASS "$P ($((SECONDS-DEBUT)) s)"; else NEUF+=($e); fi; done; RESTE=($NEUF)
    [ ${#RESTE} -gt 0 ] || break
    if grep -a -q -E '^signal: |^last panic: |==== Petari native crash report' "$ERR" 2>/dev/null; then
      SYM=$(grep -a -A16 '^host backtrace' "$ERR" | sed -E 's/^[0-9]+ +[^ ]+ +0x[0-9a-f]+ //' | grep -a -v -E 'host backtrace|crashHandler|sigtramp|pthread_kill|^abort|prepareAllocationSymbols' | head -4 | cut -c1-70 | tr '\n' '|')
      FIN="plantage $(grep -a -m1 '^signal: ' "$ERR" | cut -c1-40) $(grep -a -m1 '^last panic: ' "$ERR" | cut -c1-150) pile: $SYM"; break
    fi
    N=$(grep -a -c '\[diag-stat\]' "$ERR" 2>/dev/null); [ "$N" != "$NB" ] && { NB=$N; VU=$SECONDS; }
    if [ "$NB" -gt 0 ] && [ $((SECONDS-VU)) -gt 90 ]; then FIN="blocage : aucune image neuve depuis 90 s, dernier $(grep -a '\[diag-stat\]' "$ERR" | tail -1 | cut -c1-90)"; break; fi
    kill -0 $PID 2>/dev/null || {
      if grep -a -q 'quitting immediately' "$ERR"; then FIN="arrêt externe du jeu (signal de fin reçu : « quitting immediately »), ni plantage ni OSPanic ; à rejouer"
      else FIN="le processus s'est arrêté sans rapport ($(tail -c 160 "$ERR" | tr '\n' ' '))"; fi; break; }
    TK=$(grep -a '\[diag-stat\]' "$ERR" | tail -1 | sed -E 's/.*tick=([0-9]+).*/\1/'); [[ "$TK" == <-> ]] || TK=0
    [ "$TK" -ge "$MAXTICK" ] && { FIN="critère non atteint à l'image $MAXTICK, dernier $(grep -a '\[diag-stat\]' "$ERR" | tail -1 | cut -c1-90)"; break; }
    [ $((SECONDS-DEBUT)) -gt 900 ] && { FIN="plafond de 900 s dépassé (machine trop chargée ?), dernier $(grep -a '\[diag-stat\]' "$ERR" | tail -1 | cut -c1-90)"; break; }
  done
  kill -9 $PID 2>/dev/null; kill $JPID 2>/dev/null; wait $JPID 2>/dev/null
  # ne garder que stderr.log et le rapport : le cache (clone APFS, sans copie de blocs tant qu'il n'est pas modifié), user et tmp partent
  [[ "$R" == "$PAR"/*/* && -d "$R" ]] && rm -rf "$R/cache" "$R/tmp" "$R/user"
  # rapport .ips neuf de ce build
  IPS=""; for ips in $(find ~/Library/Logs/DiagnosticReports -name 'Petari-*.ips' -newer "$R/debut" 2>/dev/null); do grep -q "build/$BUILD/Petari" "$ips" 2>/dev/null && IPS=" ; rapport $(basename $ips)"; done
  PREM=""; for e in $RESTE; do
    if [ -z "$PREM" ]; then PREM=$e; res $e FAIL "${FIN:-critère non atteint}$IPS ($((SECONDS-DEBUT)) s)"
    else res $e FAIL "non atteint : le run s'est arrêté à l'étape $PREM"; fi
  done
  exit 0
fi

# --- Principal : en série ---
BUILD="$1"; [ -n "$BUILD" ] || { echo "usage : parcours.sh BUILD" >&2; exit 2; }
[ -d "$BUILDS/$BUILD/Petari.app" ] || { echo "build introuvable : $BUILDS/$BUILD" >&2; exit 2; }
OUT="$PAR/$BUILD-$(date +%Y%m%d-%H%M%S)"; mkdir -p "$OUT"; REPORT="$PAR/parcours-$BUILD.txt"; T0=$SECONDS
TOUTES=(); for g in $GROUPES; do conf $g; TOUTES+=($ETAPES); /bin/zsh "$0" --groupe $g "$BUILD" "$OUT"; done
# Le bilan est construit hors de tout pipeline : TOUT doit rester visible pour le code de retour (un « { } | tee » le perdait).
TOUT=0; LIGNES=("parcours $BUILD $(date '+%Y-%m-%d %H:%M') — dossier $OUT")
for e in $TOUTES; do
  if [ -f "$OUT/$e.res" ]; then IFS='|' read -r V D < "$OUT/$e.res"; else V=FAIL; D="aucun résultat"; fi
  [ "$V" = PASS ] || TOUT=1; LIGNES+=("$(printf "%-8s %-10s %s" "$e" "$V" "$D")")
done
LIGNES+=("durée $((SECONDS-T0)) s — $([ $TOUT = 0 ] && echo 'TOUT PASS' || echo 'ÉCHEC OU NON TESTÉ : ne pas publier')")
print -rl -- "${LIGNES[@]}" > "$REPORT"
print -rl -- "${LIGNES[@]}"
exit $TOUT
