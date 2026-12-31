#!/bin/zsh
# Etape de parcours sons8 (micro audio et distance d'ecoute de G2). Usage : etape-micro-v1.sh BUILD
# V1, saut au niveau, Mario depose devant le grand bloc de glace (CrystalCageOpaLL), toupie a l'image 150, enregistrement disque.
# Criteres : reglages G2 du micro appliques ; facteur de distance calcule chaque image et plausible (0,3 a 3) apres le bris ;
# SE_OJ_CRYSTL_CAGE_L_NT_BREAK (0x000503b6) demarre au bris ; RMS des 0,8 s apres le bris au moins 4 fois celui des 0,4 s avant.
# Limite : les Star Bits sortent au meme instant, le RMS ne separe pas le bris du reste. FAIL sur plantage, panique ou critere absent.
R="${ETAPE_DOSSIER:-$HOME/Library/Application Support/galaxy2-lab/claude-run}"; cd "$R" || exit 1; B=$1; E=p-micro-v1
J="$HOME/Library/Application Support/galaxy2-lab/claude-run/jeton.sh"
[ -d "$R/build/$B/Petari.app" ] || { echo "FAIL build $B absent"; exit 1; }
rm -rf "$R/$E"
GARDER_AUDIO=1 /bin/zsh "$J" /bin/zsh run.sh $E "$R/build/$B/Petari.app" 130 PETARI_V1=1 PETARI_V1_SAUT=600 PETARI_DIAG_PLACEMENT=1 \
  PETARI_DIAG_SKIP=Tico PETARI_AUDIO_TRACE=1 PETARI_AUDIO_NO_BGM=1 PETARI_DIAG_TOUPIE=150 "PETARI_DIAG_TP=900:-25490,-7480,-20340" >/dev/null 2>&1
/usr/bin/arch -arm64 /usr/bin/python3 -I - "$R/$E" <<'PY'
import array, math, re, sys
d = sys.argv[1]; L = open(d + '/stderr.log', 'rb').read().decode('latin-1').splitlines()
ok = True
def bilan(nom, res):
    global ok; print(("PASS " if res else "FAIL ") + "micro V1 " + nom); ok &= bool(res)
crash = [l for l in L if re.search(r'last panic|^signal:', l)]
if crash: print("FAIL plantage : " + crash[0][:110]); sys.exit(1)
bilan("reglages G2 du micro (proche 300, behindDolbyZ 4000)", any('[audio-micro] reglages G2' in l for l in L))
b = [i for i, l in enumerate(L) if 'start 0x000503b6 ' in l]
bilan("bris : SE_OJ_CRYSTL_CAGE_L_NT_BREAK demarre", b)
if not b: sys.exit(1)
f = [float(m.group(1)) for l in L[b[0]:] for m in [re.search(r'\[audio-micro\] distance micro-joueur=\d+ facteur=([0-9.]+) demo=0', l)] if m]
bilan(f"facteur de distance apres le bris ({f[0] if f else '-'})", f and 0.3 <= f[0] <= 3.0)
o = int(re.search(r'rawsize=(\d+)', L[b[0]]).group(1)) // 2
a = array.array('h'); a.frombytes(open(d + '/audio.raw', 'rb').read())
rms = lambda x, y: math.sqrt(sum(v * v for v in a[x:y]) / max(1, y - x))
avant, apres = rms(o - 2 * 17640, o), rms(o, o + 2 * 35280)
bilan(f"RMS au bris {apres:.0f} contre {avant:.0f} avant", apres >= 4 * max(avant, 1))
sys.exit(0 if ok else 1)
PY
