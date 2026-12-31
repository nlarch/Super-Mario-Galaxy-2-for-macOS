#!/bin/zsh
# Etape de parcours : sons et musiques du prologue V1 (prologue-son, 10 novembre). Usage : etape-sons-prologue-v1.sh BUILD.
# Un run sous jeton, son sur disque : saut au prologue a l'image 600 de FileSelect (comme la partie de Nicolas du 10 nov.), A toutes
# les 40 images (PETARI_DIAG_A), Mario pose devant Luma (1500), au village (4400) puis pres de la Spin Driver (12000).
# Criteres, dans l'ordre du prologue :
#  ouverture : bouton A -> SE_SY_TALK_OK ; lettre -> SE_SV_PEACH_OPENING_LETTER ; etoile filante -> ShootingStar joue ;
#              STM_SMG2_EV_PROLOGUE_02 demarre (0x02000026).
#  livre     : tournage de page -> SE_SY_PICTUREBOOK_NEXT_ST (bck TurnPage*) ; aucun stub « son ... non porte » restant
#              (SelectOK -> SE_SY_STORYBOOK_OK n'est pas exige : ce parcours ne passe pas toujours par la validation du texte).
#  Luma      : BGM_SMG2_EV_PROLO_03 (Mario surpris), BGM_SMG2_JG_MEETCHIKO, voix MRVoiceGraceAtTico (colonne ActionSe),
#              musique entendue (RMS > 800 sur 2 s apres PROLO_03). Non exige : sons de la bck DemoMeetTicoBaby de TicoBaby
#              (le port ne joue pas cette animation de demo, c193).
#  Bowser    : MeetKoopa WhiteOutScreen (ActionSe) ; sons de DemoKoopa (bck CastleAssault) seulement si l'assaut du chateau
#              est joue (avec Mario depose, il ne l'est pas : ligne NON MESURE, sans effet sur le resultat).
#  depart    : demo RideSpinDriver jouee, page suivante -> SE_SY_STORYBOOK_SELECT_YES.
# FAIL sur plantage, panique ou critere absent. ETAPE_DOSSIER change le dossier (defaut claude-run), ETAPE_RUN le nom du run (p-son-prologue),
# ETAPE_JUGER_SEUL=1 juge un run deja fait sans relancer le jeu.
R="${ETAPE_DOSSIER:-$HOME/Library/Application Support/galaxy2-lab/claude-run}"; cd "$R" || exit 1; B=$1
J="$HOME/Library/Application Support/galaxy2-lab/claude-run/jeton.sh"
[ -d "$R/build/$B/Petari.app" ] || { echo "FAIL build $B absent"; exit 1; }
E=${ETAPE_RUN:-p-son-prologue}
[ -n "$ETAPE_JUGER_SEUL" ] || { rm -rf "$R/$E"
GARDER_AUDIO=1 /bin/zsh "$J" /bin/zsh run.sh $E "$R/build/$B/Petari.app" 380 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_AUDIO_TRACE=1 \
  PETARI_V1_PROLOGUE=600 PETARI_DIAG_A=40 'PETARI_V1_POSER_PROLOGUE=1500:21900,-106,99640;4400:172352,10588,104260;12000:172380,11298,96489' >/dev/null 2>&1; }
/usr/bin/arch -arm64 /usr/bin/python3 -I - "$R/$E" <<'PY'
import array, math, re, sys
D = sys.argv[1]; ok = True
L = open(f'{D}/stderr.log', 'rb').read().decode('latin-1').splitlines()
a = array.array('h'); a.frombytes(open(f'{D}/audio.raw', 'rb').read())
def bilan(nom, res):
    global ok; print(("PASS " if res else "FAIL ") + "sons prologue V1 " + nom); ok &= bool(res)
def a_(pat): return any(pat in l for l in L)
def rms(t, d):
    i, j = int(t * 44100) * 2, int((t + d) * 44100) * 2
    return math.sqrt(sum(v * v for v in a[i:j]) / max(1, j - i))
def quand_apres(pat):
    i = next((k for k, l in enumerate(L) if pat in l), -1)
    for l in L[i + 1:] if i >= 0 else []:
        m = re.search(r'rawsize=(\d+)', l)
        if m: return int(m.group(1)) / 4 / 44100
bilan("aucun plantage", not any(re.search(r'last panic|^signal:', l) for l in L))
bilan("prologue demarre", a_('[v1] scene PeachCastleGalaxy demarre'))
bilan("ouverture : bouton A -> SE_SY_TALK_OK", a_('[audio-prologue] bouton A : SE_SY_TALK_OK'))
bilan("ouverture : lettre -> SE_SV_PEACH_OPENING_LETTER", a_('[audio-prologue] lettre : SE_SV_PEACH_OPENING_LETTER'))
bilan("ouverture : etoile filante -> ShootingStar joue", a_('ShootingStar joue') and a_('[audio-action] ShootingStar SE_OJ_SHOOTING_STAR_FALL'))
bilan("ouverture : STM_SMG2_EV_PROLOGUE_02 demarre", a_('[audio-bgm] start index=0 id=0x02000026'))
bilan("livre : page tournee -> SE_SY_PICTUREBOOK_NEXT_ST", any(re.search(r'\[audio-action\] TurnPage\w* SE_SY_PICTUREBOOK_NEXT', l) for l in L))
bilan("aucun son laisse en stub (« son ... non porte »)", not any(re.search(r'son \w+ non porte', l) for l in L))
bilan("Luma : demo MeetTicoBaby jouee jusqu'au dernier texte", a_('texte de demo StoryBook_MeetTicoBaby003'))
bilan("Luma : BGM_SMG2_EV_PROLO_03", a_('[audio-prologue] musique BGM_SMG2_EV_PROLO_03'))
bilan("Luma : BGM_SMG2_JG_MEETCHIKO", a_('[audio-prologue] musique BGM_SMG2_JG_MEETCHIKO'))
bilan("Luma : voix MRVoiceGraceAtTico (ActionSe)", a_('[audio-prologue] demo MeetTicoBaby MRVoiceGraceAtTico : SE_SY_OP_D_MR_GRARE_AT_TICO'))
t = quand_apres('[audio-prologue] musique BGM_SMG2_EV_PROLO_03')
r = rms(t + 0.5, 2.0) if t else 0
bilan(f"Luma : musique entendue ({r:.0f})", r > 800)
if a_('[v1-koopa] assaut du chateau'):
    bilan("Bowser : sons de DemoKoopa (bck CastleAssault)", any(re.search(r'\[audio-action\] (CastleAssault|DemoMeetKoopa) SE_B[MV]_OP_D_KOOPA', l) for l in L))
else:
    print("NON MESURE sons prologue V1 Bowser : assaut du chateau non joue par ce parcours (Mario depose), sons de la bck CastleAssault non verifies")
bilan("Bowser : MeetKoopa WhiteOutScreen", a_('[audio-prologue] demo MeetKoopa WhiteOutScreen : SE_SY_OP_D_WHITE_OUT_SCREEN_KOOPA'))
bilan("depart : demo RideSpinDriver jouee jusqu'au dernier texte", a_('texte de demo StoryBook_RideSpinDriver003'))
bilan("depart : page suivante -> SE_SY_STORYBOOK_SELECT_YES", a_(': SE_SY_STORYBOOK_SELECT_YES'))
sys.exit(0 if ok else 1)
PY
