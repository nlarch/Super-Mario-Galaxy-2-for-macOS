#!/bin/zsh
# Lance un Petari.app sur le disque préparé et garde journaux et résultat.
# Usage : run.sh ETIQUETTE CHEMIN/Petari.app [LIMITE_S] [VAR=VALEUR ...]
BASE="$HOME/Library/Application Support/galaxy2-lab"
DT="$BASE/orchestrator/direct-team-20261015/work"
LABEL="$1"; APP="$2"; LIMIT="${3:-60}"; shift 3 2>/dev/null
RUN="$BASE/claude-run/$LABEL"
# Entrees de l'hote : gardees pour les parties de Nicolas (partie-*), ignorees pour les runs de test (entrees-hote.patch.py).
EH=0; [[ $LABEL == partie-* ]] && EH=1
mkdir -p "$RUN/user" "$RUN/tmp"
cp "$BASE/claude-run/controls.txt" "$RUN/user/controls.txt"
[ -d "$RUN/cache" ] || cp -c -R "$DT/takobo-family-expansion-v1/private-runs/native-stage-composition-v111-20261024-private/cache" "$RUN/cache"
# Disque : pas d'audio.raw ni de stdout.log, sauf GARDER_AUDIO=1 ou GARDER_STDOUT=1.
AUDIOF=/dev/null; [ -n "$GARDER_AUDIO" ] && AUDIOF="$RUN/audio.raw"
SORTIE=/dev/null; [ -n "$GARDER_STDOUT" ] && SORTIE="$RUN/stdout.log"
env -i HOME="$HOME" USER=nico LOGNAME=nico LANG=C.UTF-8 LC_ALL=C.UTF-8 LC_CTYPE=C.UTF-8 \
  PATH=/usr/bin:/bin:/usr/sbin:/sbin TMPDIR="$RUN/tmp/" __CF_USER_TEXT_ENCODING=0x1F5:0x0:0x0 \
  PETARI_AUDIO_DIAG=1 PETARI_CACHE_DIR="$RUN/cache" PETARI_HANG_SAMPLE=0 PETARI_MODS=none \
  PETARI_NATIVE_MARIO_FIXTURE=1 PETARI_NATIVE_ORIGINAL_STAGE_COMPOSITION=1 \
  PETARI_PIPELINE_GLOBAL_PRECOMPILE=0 PETARI_SMOKE_BACKGROUND=0 PETARI_SMOKE_HANG_SAMPLE=0 \
  PETARI_ENTREES_HOTE="$EH" PETARI_TRACE_BOOT=1 SDL_AUDIO_DRIVER="${AUDIO_DRIVER:-disk}" SDL_AUDIO_DISK_OUTPUT_FILE="$AUDIOF" "$@" \
  /usr/bin/arch -arm64 "$APP/Contents/MacOS/Petari" --disc "$BASE/claude-run/disc" \
  --user "$RUN/user" -ApplePersistenceIgnoreState YES > "$SORTIE" 2> "$RUN/stderr.log" &
PID=$!
START=$SECONDS
# Limite en temps de jeu (8 novembre) : quand le Mac est chargé et que le jeu tombe sous 60 images/s, une seconde
# ne compte que pour la part jouée (images/s / 60, d'après la trace « frames/s since last »). Plafond : 3 x LIMITE.
# Les parties longues (LIMITE >= 3600, celles de Nicolas) gardent la limite murale.
JEU=0
while kill -0 $PID 2>/dev/null; do
  if [ "$LIMIT" -lt 3600 ]; then
    F=$(tail -c 20000 "$RUN/stderr.log" 2>/dev/null | grep -a -o '([0-9.]* frames/s since last)' | tail -1 | grep -o '[0-9.]*' | head -1)
    if [ -n "$F" ] && (( F > 1 && F < 57 )); then JEU=$(( JEU + F / 60.0 )); else JEU=$(( JEU + 1 )); fi
  else JEU=$((SECONDS - START)); fi
  if (( JEU >= LIMIT || SECONDS - START >= 3 * LIMIT )); then /usr/bin/sample $PID 1 -mayDie -file "$RUN/sample.txt" >/dev/null 2>&1; kill -9 $PID; echo "limite atteinte"; break; fi
  [ -n "$SHOT_AT" ] && [ $((SECONDS - START)) -eq "$SHOT_AT" ] && [ ! -f "$RUN/shot.png" ] && /usr/sbin/screencapture -x -o "$RUN/shot.png"
  /bin/sleep 1
done
wait $PID
echo "rc=$? duree=$((SECONDS - START))s temps-de-jeu=${JEU%.*}s"
