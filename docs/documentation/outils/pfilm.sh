#!/bin/zsh
# pfilm.sh ETIQUETTE LIMITE_S [VAR=VAL ...] : port c208 (build de claude-run, lecture seule) sous jeton.sh, run.sh de claude-ecarts
# (dossier runs/ETIQUETTE, audio.raw garde : s16 stereo 44100). Film de la fenetre toutes les 0,5 s dans films/ETIQUETTE/f-NNNN.jpg,
# temps.txt = image, secondes, nom du PNG, derniere trace de scene. Ne ferme que son propre jeu.
G="$HOME/Library/Application Support/galaxy2-lab"; E="$G/claude-ecarts"; cd "$E" || exit 1
N=$1; L=$2; shift 2; O="$E/films/$N"; rm -rf "$O" "$E/runs/$N"; mkdir -p "$O"
libre=$(df -g / | tail -1 | awk '{print $4}'); [ "$libre" -lt 25 ] && { echo "refus : $libre Go libres"; exit 1; }
APP="$G/claude-run/build/${BUILD:-c208}/Petari.app"; BIN="$APP/Contents/MacOS/Petari"
LAB=$(echo {a..z} {A..Z} {0..9} _ | tr " " ","); X="$O/xfb"
GARDER_AUDIO=1 nohup /bin/zsh "$G/claude-run/jeton.sh" /bin/zsh "$E/run.sh" "$N" "$APP" "$L" "$@" PETARI_XFB_DUMP="$X" PETARI_XFB_DUMP_EVERY=${PAS:-30} PETARI_XFB_DUMP_SPAN=1000000000 "PETARI_XFB_DUMP_LABELS=$LAB" > "$O/run.out" 2>&1 &
J=$!; T=$SECONDS; P=""
while [ -z "$P" ] && [ $((SECONDS-T)) -lt 3600 ] && kill -0 $J 2>/dev/null; do P=$(/usr/bin/pgrep -f "^/usr/bin/arch -arm64 $BIN.*runs/$N/user|^$BIN.*runs/$N/user" | tail -1); /bin/sleep 1; done
[ -z "$P" ] && { echo "jeu non lance"; exit 1; }
T0=$(date +%s); FL="$E/runs/$N/stderr.log"; i=0
# 12 nov. : images par PETARI_XFB_DUMP (image du jeu lue dans le XFB, ecran verrouille compris), une toutes les PAS images (defaut 30).
conv() { local p; for p in "$X"/xfb-*.png(N.Om); do local m=$(stat -f %m "$p"); (( $(date +%s) - m < 2 && ${1:-0} == 0 )) && continue
    local n=$(printf %05d $i); /usr/local/bin/ffmpeg -loglevel error -y -i "$p" -vf scale=1280:-1 -q:v 4 "$O/f-$n.jpg"
    echo "$n $(( m - T0 )) ${p:t:r} $(grep -a -E '\[v1[-a-z]*\] (scene|image|etape)|milestone\]' "$FL" 2>/dev/null | tail -1 | cut -c1-110)" >> "$O/temps.txt"; rm -f "$p"; i=$((i+1)); done; }
while kill -0 $P 2>/dev/null; do conv; /bin/sleep 2; done
conv 1
wait $J; tail -1 "$O/run.out"; mv "$E/runs/$N/audio.raw" "$O/" 2>/dev/null; gzip -c "$FL" > "$O/stderr.log.gz"
echo "fin $N : $(ls "$O" | grep -c '^f-') images"
