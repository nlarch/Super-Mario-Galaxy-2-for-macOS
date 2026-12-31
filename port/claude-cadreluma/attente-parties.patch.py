# Pause entre les parties d'une démo du livre (11 novembre 2026, claude-cadreluma). À charger après
# claude-cadreluma/depart-livre.patch.py (qui suit claude-bandegrise/livre-2d.patch.py) ; DemoExecutor de prologue-attente.
#
# Écart : pendant DemoMeetTicoBaby, le G2 s'arrête à la fin des parties de texte du livre, montre A (Dolphin
# claude-v1/captures/seq/pro-0295), puis tourne la page vers le plan suivant (pro-0296). Le port enchaîne les plans sans
# pause ni tournage ; seule la dernière partie attend le livre (prologue-attente).
#
# DOL :
# - Feuille Time du G2 : colonne nouvelle « WaitUserInputFlag » (hash 0x1FE4C336), lue par 0x8013C5F0 dans l'octet +0x09 de
#   chaque partie (SuspendFlag en +0x08). DemoMeetTicoBabyTime : 1 sur チコ寝ている, チコ、意味不明な言葉, チコしゃべり,
#   チコとマリオほんわか, 力みなぎる ; 0 sur マリオ驚き, チコ帽子の中へ. Le port (SMG1) ne la lit pas.
# - DemoTalkAnimCtrl 0x8013BD30 : 0x8013C400 recopie l'indicateur de la partie courante en +0x32 (0x80139140 -> 0x8013C8E0) ;
#   si +0x31 (posé à 1 par l'initialisation avec noms d'animation 0x8013BC2C, celle de TicoBaby par 0x800209B0) et +0x32 :
#   0x8013C160 :
#     démo non en pause : au pas (durée de la partie - 2) -> pause de l'exécuteur (0x801390B0 -> 0x801373E0, +0x1C = 1) ;
#     démo en pause : quand ni message (0x80021190), ni fenêtre (0x80479C90), ni texte du livre (0x801475F0) ne vivent ->
#     reprise (0x801390E0 -> 0x801373F0).
# - Livre : N8 (0x80146AE0, action 17) et N11 (0x80146B80, action 16) attendent la pause de la démo (0x80139080 -> +0x1C),
#   puis A -> N12 (fermeture) -> N14 (page tournée, TurnPageCharge pour ベビチコ出会い, capture) -> N15 -> N16.
# - Exécuteur 0x80137860 : tant que le livre est occupé (0x80147640 : N12, N14, N15, N16), la mise à jour normale est
#   remplacée : au pas 1 de N15 (0x80147780), un pas de temps (0x8013C790) fait passer à la partie suivante sous la page qui
#   tourne ; à la fin du tournage (0x801476E0), reprise normale (0x80137560).
#
# Port (DemoExecutor::movement, avant mTimeKeeper->update()) :
# - indicateurs WaitUserInputFlag lus une fois par exécuteur (createSheetParser « Time », colonne absente -> 0) ;
# - démo avec animation de dialogue (mTalkAnimCtrl non vide, comme +0x31), partie courante avec l'indicateur, PAS la dernière
#   partie (laissée à prologue-attente) : pause au pas (durée - 2) ; reprise quand le texte du livre est mort ;
# - livre occupé à fermer son texte ou à commencer le tournage (N12, N14) : démo figée ; à partir de N15 pas 1, reprise.
# Texte du livre remis en mouvement à la pause et pendant le gel (0x80147390, comme prologue-attente) : la démo fige ce qui
# n'est pas de sa distribution, et le texte ne pourrait pas se fermer.
# Une seule pause par partie (0x8013C160 ne repasse pas au pas durée - 2 une fois la démo arrêtée) : si un autre code
# reprend la démo (MeetKoopaDemoObj du port à la partie 4), la pause n'est pas reposée.
# Supposé : seuls les textes du livre comptent pour la reprise (0x80021190 et 0x80479C90, messages et fenêtres, non portés ici :
# aucune démo du livre n'en ouvre dans le prologue). Retour à l'ancien comportement : PETARI_V1_PARTIES_DIRECT=1.

_SB = PATCHES["StoryBookDemo"]
if not str(_SB["source"]).endswith("StoryBookDemo-cadre2.src.cpp"):
    sys.exit("attente-parties : StoryBookDemo n'est pas cadre2")
if not any(b"v1LivreDepartPret" in n for _, n in _SB.get("edits", [])):
    sys.exit("attente-parties : charger après depart-livre.patch.py")
_SB["edits"] = _SB["edits"] + [
    (b"void v1LivreTournerPageDemo() {\n",
     b"// 0x801475F0 : texte du livre vivant.\n"
     b"bool v1LivreTexteVivant() { V1StoryBookText* t = getV1StoryBookText(); return t != nullptr && !v1StoryBookTextIsDead(t); }\n"
     b"// Livre en train de fermer son texte ou de commencer le tournage (N12, N14) : la demo reste figee (0x80137860).\n"
     b"bool v1LivreFigeDemo() {\n"
     b"    if (sBook == nullptr) return false;\n"
     b"    return sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN12)) ||\n"
     b"           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoTurnPage)) ||\n"
     b"           (sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoNextPage)) && !MR::isGreaterEqualStep(sBook, 1));\n"
     b"}\n"
     b"void v1LivreTournerPageDemo() {\n"),
]

PATCHES["DemoExecutor"]["prefix"] += (
    b"bool v1LivreTexteVivant(); bool v1LivreFigeDemo();\n"
    b"namespace { struct V1Parties { const void* e; s32 n; bool attente[48]; bool pauseParNous; bool fige; s32 dejaPause; }; V1Parties gV1Parties[8]; }\n")

_AIDE_PARTIES = (
    b"// 0x8013C5F0 : colonne WaitUserInputFlag de la feuille Time (octet +0x09 de chaque partie au G2).\n"
    b"static V1Parties* v1Parties(DemoExecutor* ex) {\n"
    b"    for (V1Parties& p : gV1Parties) if (p.e == ex) return &p;\n"
    b"    for (V1Parties& p : gV1Parties) if (p.e == nullptr) {\n"
    b"        p.e = ex; p.n = 0; p.pauseParNous = false; p.fige = false; p.dejaPause = -1;\n"
    b"        JMapInfo* m = nullptr;\n"
    b"        const s32 n = DemoFunction::createSheetParser(ex, \"Time\", &m);\n"
    b"        const bool col = m != nullptr && m->searchItemInfo(\"WaitUserInputFlag\") >= 0;\n"
    b"        for (s32 i = 0; i < n && i < 48; i++) { s32 v = 0; if (col) MR::getCsvDataS32(&v, m, \"WaitUserInputFlag\", i); p.attente[i] = v != 0; p.n = i + 1; }\n"
    b"        std::fprintf(stderr, \"[v1-parties] %s : %d parties, WaitUserInputFlag %s\\n\", ex->mSheetName, int(p.n), col ? \"lu\" : \"absent\");\n"
    b"        return &p;\n"
    b"    }\n"
    b"    return nullptr;\n"
    b"}\n\n")

PATCHES["DemoExecutor"]["edits"] += [
    (b"void DemoExecutor::movement() {\n",
     _AIDE_PARTIES + b"void DemoExecutor::movement() {\n"),
    (b"    mTimeKeeper->update();\n",
     b"    if (std::getenv(\"PETARI_V1\") && !std::getenv(\"PETARI_V1_PARTIES_DIRECT\") && mTalkAnimCtrl.begin() != mTalkAnimCtrl.end()\n"
     b"        && mTimeKeeper->mSubPartInfos != nullptr) {\n"
     b"        V1Parties* vp = v1Parties(this);\n"
     b"        const s32 ip = mTimeKeeper->_18;\n"
     b"        if (vp != nullptr && ip >= 0 && ip < vp->n) {\n"
     b"            // 0x80137860 : livre qui ferme son texte ou commence le tournage -> demo figee ; reprise a N15 pas 1.\n"
     b"            if (v1LivreFigeDemo()) {\n"
     b"                if (!vp->fige) { vp->fige = true; std::fprintf(stderr, \"[v1-parties] %s : livre occupe, demo figee (0x80137860)\\n\", mSheetName); }\n"
     b"                if (V1StoryBookText* t = getV1StoryBookText()) v1StoryBookTextMouvement(t);\n"
     b"                return;\n"
     b"            }\n"
     b"            if (vp->fige) { vp->fige = false; std::fprintf(stderr, \"[v1-parties] %s : page engagee, la demo reprend (0x80147780)\\n\", mSheetName); }\n"
     b"            const bool derniere = ip == mTimeKeeper->mNumPartInfos - 1;\n"
     b"            if (ip < vp->dejaPause) vp->dejaPause = -1;  // demo relancee\n"
     b"            if (vp->attente[ip] && !derniere) {\n"
     b"                // 0x8013C160 : pause a (duree - 2), reprise quand plus aucun texte du livre ne vit.\n"
     b"                if (!mTimeKeeper->mIsPaused && vp->dejaPause != ip && mTimeKeeper->mCurrentStep == mTimeKeeper->mSubPartInfos->mTotalStep - 2) {\n"
     b"                    mTimeKeeper->mIsPaused = true; vp->pauseParNous = true; vp->dejaPause = ip;\n"
     b"                    if (V1StoryBookText* t = getV1StoryBookText()) v1StoryBookTextMouvement(t);  // 0x80147390 : texte remis en mouvement\n"
     b"                    std::fprintf(stderr, \"[v1-parties] %s : fin de la partie %d, demo en pause, attente de A (0x8013C160)\\n\", mSheetName, int(ip));\n"
     b"                } else if (mTimeKeeper->mIsPaused && vp->pauseParNous && !v1LivreTexteVivant() && !v1LivreFigeDemo()) {\n"
     b"                    mTimeKeeper->mIsPaused = false; vp->pauseParNous = false;\n"
     b"                    std::fprintf(stderr, \"[v1-parties] %s : texte du livre ferme, reprise (0x801390E0)\\n\", mSheetName);\n"
     b"                }\n"
     b"            }\n"
     b"        }\n"
     b"    }\n"
     b"    mTimeKeeper->update();\n"),
]
