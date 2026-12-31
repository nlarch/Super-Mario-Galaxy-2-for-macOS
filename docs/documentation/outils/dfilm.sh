#!/bin/zsh
# 12 nov. : images par DumpFrames (ecran verrouille), une sur PAS (defaut 15) gardee en JPEG, numero = image de Dolphin.
# dfilm.sh ETIQUETTE PROFIL ROUTE [MAX_IMAGES=1600] : vrai jeu dans Dolphin, profil claude-ecarts/dolphin/PROFIL (a cette session seule),
# sous jeton.sh, route = fichier zsh (fonctions in, Ap, marque). Film de la fenetre toutes les 0,5 s dans films/ETIQUETTE/f-NNNN.jpg,
# temps.txt (image, secondes depuis le lancement, marques). Son : Dump/Audio/*.wav copie dans le film. Seul le Dolphin lance ici est ferme.
G="$HOME/Library/Application Support/galaxy2-lab"; E="$G/claude-ecarts"; U="$E/dolphin/$2"; P="$U/Pipes/pipe1"
I=/Users/nico/Documents/Github/galaxy2-lab/native/tools/diag/dolphin_input.py; BIN="$G/claude-v1/JeuV1.app/Contents/MacOS/Dolphin"
N=$1; RT=$3; MAX=${4:-1600}; O="$E/films/$N"; rm -rf "$O"; mkdir -p "$O"
libre=$(df -g / | tail -1 | awk '{print $4}'); [ "$libre" -lt 25 ] && { echo "refus : $libre Go libres"; exit 1; }
[ -p "$P" ] || { rm -f "$P"; mkfifo "$P"; }
rm -rf "$U/Dump/Audio" "$U/Dump/Frames"; mkdir -p "$U/Dump/Audio" "$U/Dump/Frames"
nohup /bin/zsh "$G/claude-run/jeton.sh" "$BIN" -u "$U" -b -e "$G/discs/Galaxy2-USA.nkit.iso" > "$O/dolphin.log" 2>&1 &
J=$!
S=$SECONDS; D=""; while [ -z "$D" ] && [ $((SECONDS-S)) -lt 3600 ]; do D=$(/usr/bin/pgrep -f "^$BIN -u $U" | head -1); [ -n "$D" ] || /bin/sleep 2; done
[ -z "$D" ] && { kill $J 2>/dev/null; echo "PAS DE PLACE"; exit 3; }
T0=$SECONDS; T0E=$(date +%s); echo "dolphin $D" >> "$O/temps.txt"
fin() { touch "$O/stop"; kill "$D" 2>/dev/null; /bin/sleep 3; kill -0 "$D" 2>/dev/null && kill -9 "$D"; echo "ferme $D" >> "$O/temps.txt"; /bin/sleep 1
  cp "$U"/Dump/Audio/*.wav "$O/" 2>/dev/null; rm -rf "$U/Dump/Audio" "$U/Dump/Frames"; }
trap fin EXIT INT TERM
( FR="$U/Dump/Frames"; while kill -0 $D 2>/dev/null && [ ! -f "$O/stop" ]; do
    # DumpFrames (une PNG par image, ecran verrouille compris) : garde une image sur PAS en JPEG dans le film, supprime le reste.
    now=$(date +%s); for p in "$FR"/framedump_*.png(N); do
      m=$(stat -f %m "$p"); (( now - m < 2 )) && continue
      n=${${p:t:r}#framedump_}; if (( n % ${PAS:-15} == 0 )); then
        f=$(printf %05d $n); /usr/local/bin/ffmpeg -loglevel error -y -i "$p" -q:v 4 "$O/f-$f.jpg" && echo "$f $(( m - T0E ))" >> "$O/temps.txt"; fi
      rm -f "$p"; done; /bin/sleep 2; done ) &
F=$!
in() { /usr/bin/python3 -I "$I" "$P" "$@"; }
Ap() { in PRESS_A w0.7 RELEASE_A; }
S_() { in SET_MAIN_$1; }
marque() { echo "MARQUE $1 $(( $(date +%s) - T0E ))" >> "$O/temps.txt"; }
source "$RT"
marque fin-route; touch "$O/stop"; wait $F
echo "fin $N : $(ls "$O" | grep -c '^f-') images"
