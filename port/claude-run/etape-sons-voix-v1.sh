#!/bin/zsh
# Etape de parcours : voix et musique du prologue (voix-son, 12 novembre). Usage : etape-sons-voix-v1.sh BUILD.
# Retour de Nicolas sur c208 : voix de Bowser et Peach a peine audibles, musique trop forte, « pas » pendant les scenes.
# Run p-voix-son (330 s, route de etape-koopa-v1.sh, son garde) : lettre de Peach puis MeetKoopa.
# Criteres :
#  - sans plantage ; lettre jouee ; MeetKoopa jouee jusqu'au fondu blanc ;
#  - BgmParam applique (G2 0x80089480) : 177 musiques, STM_SMG2_EV_PROLOGUE_02 (musique de la lettre) a 63 ;
#  - atterrissage de Bowser (SE_BV/BM_OP_D_KOOPA_LAND) joue une seule fois (c208 : 7 fois, une par pause de la demo) ;
#  - niveau de la musique de 2,5 a 4,5 s apres la lettre < SEUIL_MUSIQUE=3000 (Dolphin 2 254 et 2 505 sur deux parties ;
#    c208 3 203, 3 494, 3 396 ; avec BgmParam 2 731 et 2 483).
# Affiche sans juger (INFO) le rapport voix / musique : lettre (voix 0,3-1,3 s / musique 2,5-4,5 s apres la lettre ; Dolphin
# +3,5 et +3,8 dB, c208 +0,3 a +1,0 dB, avec BgmParam +0,5 et +2,4 dB : trop variable d'un run a l'autre pour trancher) et
# MeetKoopa (mediane des voix de Bowser, 0,1-0,9 s, sur le 20e centile de la scene ; Dolphin +2,7 dB, c208 +8,8 dB).
# ETAPE_DOSSIER change le dossier (defaut claude-run) ; ETAPE_JUGER_SEUL=1 juge le run deja fait sans relancer le jeu.
R="${ETAPE_DOSSIER:-$HOME/Library/Application Support/galaxy2-lab/claude-run}"; cd "$R" || exit 1; B=$1
J="$HOME/Library/Application Support/galaxy2-lab/claude-run/jeton.sh"
[ -n "$ETAPE_JUGER_SEUL" ] || [ -d "$R/build/$B/Petari.app" ] || { echo "FAIL build $B absent"; exit 1; }
if [ -z "$ETAPE_JUGER_SEUL" ]; then
  rm -rf "$R/p-voix-son"
  GARDER_AUDIO=1 /bin/zsh "$J" /bin/zsh run.sh p-voix-son "$R/build/$B/Petari.app" 330 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 \
    PETARI_V1_PROLOGUE=600 PETARI_DIAG_A=40:30000 PETARI_AUDIO_TRACE=1 \
    "PETARI_V1_DEMO_POSER=3000:21999,-1400,99640;7000:165035,11280,100997;7300:165405,10977,102137;8200:173235,10380,103568" >/dev/null 2>&1
fi
/usr/bin/arch -arm64 /usr/bin/python3 -I - "$R" "${SEUIL_MUSIQUE:-3000}" <<'PY'
import array, math, os, re, sys
R, seuil = sys.argv[1], float(sys.argv[2]); ok = True; D = f'{R}/p-voix-son'
def bilan(nom, res):
    global ok; print(("PASS " if res else "FAIL ") + "voix du prologue " + nom); ok &= bool(res)
p = f'{D}/stderr.log'
L = open(p, 'rb').read().decode('latin-1').splitlines() if os.path.exists(p) else []
raw = f'{D}/audio.raw'; n = os.path.getsize(raw) // 4 if os.path.exists(raw) else 0
def rms(a, b):
    if a < 0 or int(b * 44100) > n: return 0.0
    with open(raw, 'rb') as fh:
        fh.seek(int(a * 44100) * 4); x = array.array('h'); x.frombytes(fh.read(int((b - a) * 44100) * 4))
    return math.sqrt(sum(v * v for v in x) / max(1, len(x)))
def t_se(code):
    out = []
    for l in L:
        m = re.search(r'\[audio-se\] start (0x[0-9a-f]+) rawsize=(\d+)', l)
        if m and int(m.group(1), 16) == code: out.append(int(m.group(2)) / 176400)
    return out
db = lambda r: 20 * math.log10(r) if r > 0 else -99
bilan("sans plantage", L and not any(re.search(r'last panic|^signal:', l) for l in L))
lettre = t_se(0x000a00e2)
bilan("lettre jouee (SE_SV_PEACH_OPENING_LETTER)", bool(lettre))
fin = t_se(0x00000139)
bilan("MeetKoopa jouee jusqu'au fondu blanc", bool(fin))
bilan("BgmParam applique (177 musiques)", any('[audio-bgmparam] 177 musiques' in l for l in L))
bilan("musique de la lettre a 63 (STM_SMG2_EV_PROLOGUE_02)", any(re.search(r'\[audio-bgmparam\] STM_SMG2_EV_PROLOGUE_02 \S+ \d+ -> 63', l) for l in L))
land = sum(1 for l in L if re.search(r'\[audio-action\] DemoMeetKoopa SE_BV_OP_D_KOOPA_LAND', l))
bilan("atterrissage de Bowser joue une fois (%d)" % land, land == 1)
if lettre:
    t = lettre[0]; m, v = rms(t + 2.5, t + 4.5), rms(t + 0.3, t + 1.3)
    bilan("musique apres la lettre sous %.0f (%.0f)" % (seuil, m), 0 < m < seuil)
    print("INFO lettre : voix %.0f, musique %.0f, rapport %+.1f dB (Dolphin +3,5 / +3,8)" % (v, m, db(v / m) if m else -99))
voix = sorted(x for c in (0x12e, 0x12f, 0x130, 0x131, 0x132, 0x133, 0x134, 0x135, 0x136, 0x12c) for x in t_se(c))
if voix and fin:
    t0, t1 = voix[0] - 10, fin[0]
    w = sorted(rms(t0 + i * 0.25, t0 + i * 0.25 + 0.25) for i in range(int((t1 - t0) / 0.25)))
    fond = w[len(w) // 5] if w else 0
    r = sorted(rms(x + 0.1, x + 0.9) / fond for x in voix) if fond else []
    if r: print("INFO MeetKoopa : %d voix de Bowser, fond %.0f, mediane %+.1f dB (Dolphin +2,7, c208 +8,8)" % (len(r), fond, db(r[len(r) // 2])))
sys.exit(0 if ok else 1)
PY
