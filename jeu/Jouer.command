#!/bin/zsh
# Galaxy 2 (port Mac) : lance une partie depuis ce dossier, sans rien d'autre.
J="${0:A:h}"
S="$J/sauvegarde"
mkdir -p "$S/tmp"
[ -f "$S/controls.txt" ] || cp "$J/controls.txt" "$S/controls.txt"
exec env -i HOME="$HOME" USER="$USER" LOGNAME="$USER" LANG=C.UTF-8 LC_ALL=C.UTF-8 LC_CTYPE=C.UTF-8 \
  PATH=/usr/bin:/bin:/usr/sbin:/sbin TMPDIR="$S/tmp/" __CF_USER_TEXT_ENCODING=0x1F5:0x0:0x0 \
  PETARI_AUDIO_DIAG=1 PETARI_CACHE_DIR="$J/cache" PETARI_HANG_SAMPLE=0 PETARI_MODS=none \
  PETARI_NATIVE_MARIO_FIXTURE=1 PETARI_NATIVE_ORIGINAL_STAGE_COMPOSITION=1 \
  PETARI_PIPELINE_GLOBAL_PRECOMPILE=0 PETARI_SMOKE_BACKGROUND=0 PETARI_SMOKE_HANG_SAMPLE=0 \
  PETARI_ENTREES_HOTE=1 SDL_AUDIO_DRIVER=coreaudio \
  PETARI_V1=1 PETARI_V1_PROLOGUE_REEL=1 PETARI_DIAG_PLACEMENT=1 \
  /usr/bin/arch -arm64 "$J/Petari.app/Contents/MacOS/Petari" --disc "$J/disque" \
  --user "$S" -ApplePersistenceIgnoreState YES 2> "$S/dernier-lancement.log"
