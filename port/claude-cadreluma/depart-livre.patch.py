# Départ différé des démos du livre (11 novembre 2026, claude-cadreluma). À charger après claude-bandegrise/livre-2d.patch.py
# (StoryBookDemo = cadre2 + livre-2d) et après claude-transfo/prologue-attente.patch.py (DemoExecutor).
#
# Écart : au début de la rencontre du Luma (DemoMeetTicoBaby), le port coupe net de la vue 2D au gros plan, puis la page remonte
# d'environ 60 px pendant 1 s et la scène 3D apparaît dessous (sondes c203 chute1 et marche1, p0274 à p0282 : 61, 59, 53, 42,
# 32 lignes). Ce n'est pas un artefact de PETARI_V1_DEMO_POSER : la marche normale (passage de page 1, page 2, Luma) le montre
# aussi. Dans Dolphin (claude-v1/captures/seq/pro-0287 et pro-0288), le changement de plan se fait sous une page qui tourne.
#
# DOL :
# - 0x80136DE0 (départ d'un exécuteur de démo) : 0x801474A0(nom) = scène livre (0x80056BE0) ET nom hors de { ピーチからの手紙,
#   クッパ最終戦突入, ノーマルエンディング１ } (0x8068120C, 0x80681220, 0x80681234). Si vrai : 0x80147830 (livre hors N17 :
#   texte tué, N14 = page tournée par la démo, TurnPageCharge pour ベビチコ出会い, capture) et drapeau +0x3CC = 1, SANS lancer
#   le gardien de temps, la caméra, les feuilles ni les animations de dialogue (0x8013C770, 0x80135140, 0x80136FE0,
#   0x80136F60). Les messages de départ aux acteurs partent tout de suite (boucle commune).
# - 0x80137650 (début du mouvement de l'exécuteur) : tant que +0x3CC, la démo attend ; dès 0x80147780 (livre en N15 au pas 1 :
#   page courante capturée, tournage engagé) : départ différé (0x80031120, 0x8013C770, 0x80135140, 0x801395D0, 0x80134960,
#   feuilles, animations). 0x801476E0 (fin du tournage) remet +0x3CC à 0.
# Le changement de plan a donc lieu sous la page qui tourne.
#
# Port :
# - DemoExecutor::start : si la démo doit attendre le livre, seul le cast est lancé ; le livre tourne la page
#   (v1LivreTournerPageDemo = 0x80147830). Sinon, départ inchangé.
# - DemoExecutor::movement : tant que la démo attend, rien n'avance ; dès que le livre est en N15 au pas 1 ou plus
#   (v1LivreDepartPret, 0x80147780), départ différé : temps, caméra, feuilles, animations.
# Supposé, et différent du G2 : la condition « livre dans la distribution de la démo » remplace isStageStoryBook. Le livre
# n'est pas un objet de scène dans le port. Cela écarte la démo de passage de page (絵本瞬間移動デモ, sans distribution), qui a
# son propre tournage (N2 à N7). Les démos concernées sont celles dont le livre fait partie de la distribution, hors les trois
# noms du G2 : ベビチコ出会い, ピーチ誘拐 et スピンドライバ初出 (TurnPageShort au départ, comme au G2).
# Retour à l'ancien départ : PETARI_V1_DEPART_DIRECT=1.

def _cesc(s):
    return "".join("\\%03o" % c for c in s.encode("cp932")).encode()

_SB = PATCHES["StoryBookDemo"]
if not str(_SB["source"]).endswith("StoryBookDemo-cadre2.src.cpp"):
    sys.exit("depart-livre : StoryBookDemo n'est pas cadre2")
_SB["edits"] = _SB.get("edits", []) + [
    (b"void v1LivreTournerPageDemo() {\n",
     b"// 0x80147780 : livre en N15 au pas 1 (page courante capturee, tournage engage) -> depart differe de la demo (0x80137650).\n"
     b"// Garde-fou : livre absent, ou ni en N14 ni en N15 (tournage deja fini ou jamais commence) -> depart.\n"
     b"bool v1LivreDepartPret() {\n"
     b"    if (sBook == nullptr) return true;\n"
     b"    const bool n14 = sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoTurnPage));\n"
     b"    const bool n15 = sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoNextPage));\n"
     b"    if (n15 && MR::isGreaterEqualStep(sBook, 1)) return true;\n"
     b"    return !n14 && !n15;\n"
     b"}\n"
     b"LiveActor* v1LivreActeur() { return sBook; }\n"
     b"void v1LivreTournerPageDemo() {\n"),
]

_PEACH = _cesc("ピーチからの手紙"); _FINAL = _cesc("クッパ最終戦突入"); _END1 = _cesc("ノーマルエンディング１")
PATCHES["DemoExecutor"]["prefix"] += (
    b"class LiveActor; bool v1LivreExiste(); bool v1LivreDepartPret(); LiveActor* v1LivreActeur(); void v1LivreTournerPageDemo();\n"
    b"namespace { const void* gV1Differee[8]; }\n")

_AIDE = (
    b"// 0x801474A0 : nom hors de la liste du G2 (et, suppose, livre dans la distribution de la demo).\n"
    b"static bool v1DoitAttendreLivre(const char* nom, LiveActorGroup* groupe) {\n"
    b"    if (!std::getenv(\"PETARI_V1\") || std::getenv(\"PETARI_V1_DEPART_DIRECT\") || !v1LivreExiste() || nom == nullptr) return false;\n"
    b"    if (MR::isEqualString(nom, \"" + _PEACH + b"\") || MR::isEqualString(nom, \"" + _FINAL + b"\")\n"
    b"        || MR::isEqualString(nom, \"" + _END1 + b"\")) return false;\n"
    b"    LiveActor* livre = v1LivreActeur();\n"
    b"    if (livre == nullptr || groupe == nullptr) return false;\n"
    b"    for (s32 i = 0; i < groupe->getObjNum(); i++) if (groupe->getActor(i) == livre) return true;\n"
    b"    return false;\n"
    b"}\n\n")

PATCHES["DemoExecutor"]["edits"] += [
    (b"    mTimeKeeper->start();\n"
     b"    mCameraKeeper->start();\n"
     b"    std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::start));\n"
     b"\n"
     b"    std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(), std::mem_func(&DemoTalkAnimCtrl::startDemo));\n",
     b"    bool v1Diff = false;\n"
     b"    if (v1DoitAttendreLivre(mName, mGroup)) for (const void*& d : gV1Differee) if (d == nullptr) { d = this; v1Diff = true; break; }\n"
     b"    if (v1Diff) {\n"
     b"        v1LivreTournerPageDemo();  // 0x80136DE0 : 0x80147830, drapeau +0x3CC\n"
     b"        std::fprintf(stderr, \"[v1-depart] %s : depart differe, le livre tourne la page (0x80136DE0)\\n\", mSheetName);\n"
     b"    } else {\n"
     b"    mTimeKeeper->start();\n"
     b"    mCameraKeeper->start();\n"
     b"    std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::start));\n"
     b"\n"
     b"    std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(), std::mem_func(&DemoTalkAnimCtrl::startDemo));\n"
     b"    }\n"),
    (b"void DemoExecutor::movement() {\n",
     _AIDE + b"void DemoExecutor::movement() {\n"
     b"    for (const void*& d : gV1Differee) if (d == this) {\n"
     b"        if (!v1LivreDepartPret()) return;  // 0x80137650 : attente du livre\n"
     b"        d = nullptr;\n"
     b"        mTimeKeeper->start();\n"
     b"        mCameraKeeper->start();\n"
     b"        std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::start));\n"
     b"        std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(), std::mem_func(&DemoTalkAnimCtrl::startDemo));\n"
     b"        std::fprintf(stderr, \"[v1-depart] %s : livre en N15, depart de la demo (0x80137650 / 0x80147780)\\n\", mSheetName);\n"
     b"        break;\n"
     b"    }\n"),
]
