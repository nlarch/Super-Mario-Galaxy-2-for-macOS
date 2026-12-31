#!/bin/zsh
# Etape de parcours : voix de Peach sur sa lettre (lettre-son, 11 novembre). Usage : etape-sons-lettre-v1.sh BUILD.
# Detecte la voix perdue : l'onde de SE_SV_PEACH_OPENING_LETTER (banque 115, prog 0) n'etait pas prechargee, la note partait
# sans canal et seul le jingle SE_SY_LETTER_APPEAR s'entendait (c205).
# Criteres (run p-lettre-son : prologue, A toutes les 40 images, 150 s de jeu) :
#  - sans plantage ; la lettre apparait et lance SE_SV_PEACH_OPENING_LETTER (0x000a00e2) ;
#  - l'onde de la voix est chargee a l'entree du niveau (« niveau banque 115 prog 0 ») et jamais a la demande ;
#  - niveau sonore de 0,8 a 1,35 s apres la lettre > SEUIL_VOIX (c205 : 2 937 ; c205 + lettre-son : 4 679 ;
#    Dolphin : la lettre fait passer le niveau d'environ 2 300 a 3 500-4 400 pendant environ 2 s).
# ETAPE_DOSSIER change le dossier (defaut claude-run) ; ETAPE_JUGER_SEUL=1 juge le run deja fait sans relancer le jeu.
R="${ETAPE_DOSSIER:-$HOME/Library/Application Support/galaxy2-lab/claude-run}"; cd "$R" || exit 1; B=$1
J="$HOME/Library/Application Support/galaxy2-lab/claude-run/jeton.sh"
[ -n "$ETAPE_JUGER_SEUL" ] || [ -d "$R/build/$B/Petari.app" ] || { echo "FAIL build $B absent"; exit 1; }
if [ -z "$ETAPE_JUGER_SEUL" ]; then
  rm -rf "$R/p-lettre-son"
  GARDER_AUDIO=1 /bin/zsh "$J" /bin/zsh run.sh p-lettre-son "$R/build/$B/Petari.app" 150 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 \
    PETARI_AUDIO_TRACE=1 PETARI_V1_PROLOGUE=600 PETARI_DIAG_A=40 >/dev/null 2>&1
fi
/usr/bin/arch -arm64 /usr/bin/python3 -I - "$R" <<'PY'
import array, math, os, re, sys
R = sys.argv[1]; ok = True
SEUIL_VOIX = 3800
def bilan(nom, res):
    global ok; print(("PASS " if res else "FAIL ") + "lettre de Peach " + nom); ok &= bool(res)
p = f'{R}/p-lettre-son/stderr.log'
L = open(p, 'rb').read().decode('latin-1').splitlines() if os.path.exists(p) else []
a = array.array('h')
if os.path.exists(f'{R}/p-lettre-son/audio.raw'): a.frombytes(open(f'{R}/p-lettre-son/audio.raw', 'rb').read())
bilan("sans plantage", L and not any(re.search(r'last panic|^signal:', l) for l in L))
bilan("la lettre lance ses sons", any('[audio-prologue] lettre : SE_SV_PEACH_OPENING_LETTER' in l for l in L))
t = None
for l in L:
    m = re.search(r'\[audio-se\] start 0x000a00e2 rawsize=(\d+)', l)
    if m: t = int(m.group(1)) / 4 / 44100; break
bilan("SE_SV_PEACH_OPENING_LETTER demarre", t is not None)
bilan("onde de la voix prechargee (banque 115 prog 0)", any('[audio-ondes] niveau banque 115 prog 0' in l for l in L))
bilan("onde de la voix jamais chargee a la demande", not any('[audio-ondes] demande banque 115 ' in l for l in L))
def rms(t0, d):
    i, j = int(t0 * 44100) * 2, int((t0 + d) * 44100) * 2
    return math.sqrt(sum(v * v for v in a[i:j]) / max(1, j - i)) if j <= len(a) else 0
r = rms(t + 0.8, 0.55) if t else 0
bilan(f"voix entendue de 0,8 a 1,35 s apres la lettre ({r:.0f})", r > SEUIL_VOIX)
sys.exit(0 if ok else 1)
PY
