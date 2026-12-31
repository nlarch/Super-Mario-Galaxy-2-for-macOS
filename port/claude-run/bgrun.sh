#!/bin/zsh
# Lance un build en arriere-plan sans prendre le focus. Usage : bgrun.sh NOM ETIQUETTE [VAR=VALEUR ...]
RUNROOT="$HOME/Library/Application Support/galaxy2-lab/claude-run"; cd "$RUNROOT" || exit 1
B="$1"; R="$RUNROOT/$2"; shift 2
mkdir -p "$R/user" "$R/tmp"; cp controls.txt "$R/user/"; [ -d "$R/cache" ] || cp -c -R cache-base "$R/cache" || mkdir -p "$R/cache"
# Disque : pas d'audio.raw ni de stdout.log, sauf GARDER_AUDIO=1 ou GARDER_STDOUT=1.
AUDIOF=/dev/null; [ -n "$GARDER_AUDIO" ] && AUDIOF="$R/audio.raw"
SORTIE=/dev/null; [ -n "$GARDER_STDOUT" ] && SORTIE="$R/stdout.log"
# Deux jeux au plus sur le Mac : le jeton garde sa place tant que le jeu tourne, donc binaire direct, pas open.
nohup /bin/zsh "$RUNROOT/jeton.sh" /usr/bin/env -i HOME="$HOME" USER=nico LOGNAME=nico LANG=C.UTF-8 LC_ALL=C.UTF-8 LC_CTYPE=C.UTF-8 PATH=/usr/bin:/bin:/usr/sbin:/sbin TMPDIR="$R/tmp/" __CF_USER_TEXT_ENCODING=0x1F5:0x0:0x0 PETARI_AUDIO_DIAG=1 PETARI_CACHE_DIR="$R/cache" PETARI_HANG_SAMPLE=0 PETARI_MODS=none PETARI_NATIVE_MARIO_FIXTURE=1 PETARI_NATIVE_ORIGINAL_STAGE_COMPOSITION=1 PETARI_PIPELINE_GLOBAL_PRECOMPILE=0 PETARI_SMOKE_BACKGROUND=0 PETARI_SMOKE_HANG_SAMPLE=0 PETARI_TRACE_BOOT=1 SDL_AUDIO_DRIVER=disk SDL_AUDIO_DISK_OUTPUT_FILE="$AUDIOF" PETARI_DIAG_PLACEMENT=1 "PETARI_DIAG_SKIP=$(cat skip.txt)" "$@" /usr/bin/arch -arm64 "$RUNROOT/build/$B/Petari.app/Contents/MacOS/Petari" --disc "$RUNROOT/disc" --user "$R/user" -ApplePersistenceIgnoreState YES > "$SORTIE" 2> "$R/stderr.log" &
disown
