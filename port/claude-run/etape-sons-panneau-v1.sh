#!/bin/zsh
# Etape de parcours : sons du panneau de la carte au vaisseau (panneau-son, 11 novembre). Usage : etape-sons-panneau-v1.sh BUILD.
# Detecte le panneau muet de c206 : le port jouait « SE_OJ_WORLD_MAP_PANEL_ON », absent de G2 (« missing sound »).
# Criteres (run p-panneau-son : vaisseau, scenario 2, Mario pose sur le panneau a l'image 600, 90 s de jeu) :
#  - sans plantage ; aucun « missing sound » pour le panneau ;
#  - Mario monte : RideOnTrg (SE_OJ_M_SHIP_ENGINE_SWITCH_RIDE) ; demo : action Access (SE_OJ_M_SHIP_ENGINE_SWITCH_ON) et
#    EngineStarting (SE_OJ_LV_M_SHIP_ENGINE_START_UP) ;
#  - l'onde de SWITCH_RIDE (banque 78, prog 104) est prechargee et jamais chargee a la demande (sinon la note est perdue).
# Le niveau de 0 a 0,5 s apres la montee est affiche (INFO), pas juge : sur un seul run, pn2 (onde a la demande) 2 548 / 1 973,
# pn3 (onde prechargee) 2 732 / 3 102 ; la musique et les moteurs du vaisseau couvrent le reste. Dolphin : pic 5 546 a la montee.
# ETAPE_DOSSIER change le dossier (defaut claude-run) ; ETAPE_JUGER_SEUL=1 juge le run deja fait sans relancer le jeu.
R="${ETAPE_DOSSIER:-$HOME/Library/Application Support/galaxy2-lab/claude-run}"; cd "$R" || exit 1; B=$1
J="$HOME/Library/Application Support/galaxy2-lab/claude-run/jeton.sh"
[ -n "$ETAPE_JUGER_SEUL" ] || [ -d "$R/build/$B/Petari.app" ] || { echo "FAIL build $B absent"; exit 1; }
if [ -z "$ETAPE_JUGER_SEUL" ]; then
  rm -rf "$R/p-panneau-son"
  GARDER_AUDIO=1 /bin/zsh "$J" /bin/zsh run.sh p-panneau-son "$R/build/$B/Petari.app" 90 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 \
    PETARI_V1_VAISSEAU=600 PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU_SCENARIO=2 PETARI_V1_PANNEAU_TP=600 PETARI_AUDIO_TRACE=1 >/dev/null 2>&1
fi
/usr/bin/arch -arm64 /usr/bin/python3 -I - "$R" <<'PY'
import array, math, os, re, sys
R = sys.argv[1]; ok = True
def bilan(nom, res):
    global ok; print(("PASS " if res else "FAIL ") + "panneau du vaisseau " + nom); ok &= bool(res)
p = f'{R}/p-panneau-son/stderr.log'
L = open(p, 'rb').read().decode('latin-1').splitlines() if os.path.exists(p) else []
a = array.array('h')
if os.path.exists(f'{R}/p-panneau-son/audio.raw'): a.frombytes(open(f'{R}/p-panneau-son/audio.raw', 'rb').read())
bilan("sans plantage", L and not any(re.search(r'last panic|^signal:', l) for l in L))
bilan("Mario monte sur le panneau", any('[v1-panneau] Mario monte sur le panneau' in l for l in L))
bilan("aucun son absent du jeu", not any('missing sound' in l and 'WORLD_MAP_PANEL' in l for l in L))
t = None
for l in L:
    m = re.search(r'\[audio-action\] RideOnTrg SE_OJ_M_SHIP_ENGINE_SWITCH_RIDE rawsize=(\d+)', l)
    if m: t = int(m.group(1)) / 4 / 44100; break
bilan("RideOnTrg : SE_OJ_M_SHIP_ENGINE_SWITCH_RIDE", t is not None)
bilan("action Access : SE_OJ_M_SHIP_ENGINE_SWITCH_ON", any('[audio-action] Access SE_OJ_M_SHIP_ENGINE_SWITCH_ON' in l for l in L))
bilan("EngineStarting : SE_OJ_LV_M_SHIP_ENGINE_START_UP", any('[audio-action] EngineStarting SE_OJ_LV_M_SHIP_ENGINE_START_UP' in l for l in L))
def rms(t0, d):
    i, j = int(t0 * 44100) * 2, int((t0 + d) * 44100) * 2
    return math.sqrt(sum(v * v for v in a[i:j]) / max(1, j - i)) if j <= len(a) else 0
bilan("onde de SWITCH_RIDE prechargee (banque 78 prog 104)", any('[audio-ondes] niveau banque 78 prog 104' in l for l in L))
bilan("onde de SWITCH_RIDE jamais chargee a la demande", not any('[audio-ondes] demande banque 78 prog 104 ' in l for l in L))
print("INFO niveau de 0 a 0,5 s apres la montee : %.0f" % (rms(t, 0.5) if t else 0))
sys.exit(0 if ok else 1)
PY
