# V1 : entrées de la carte du monde 1 (11 novembre 2026, partie de Nicolas sur c206, claude-run/partie-v1-20261111-182432).
# À charger après carte-fidele et lubba-carte. Trois écarts avec le vrai jeu, vus dans son journal et dans Dolphin :
# 1. Première ouverture : Lubba parle (SceneCommonMessage, flux « WorldMapNewsStartWorld01 » : message Flow000, un événement,
#    message Flow001 ; Dolphin claude-carte-v1/ref/garde/g-p8 à f-p12). Le port affichait Lubba sans dialogue. Ici, Lubba dit
#    les deux pages ; la carte n'écoute pas A pendant ce temps ; à la fin, Lubba s'efface (lubba-carte le cache).
# 2. A sur le vaisseau ne quitte pas la carte : dans Dolphin (ref/garde/f-p13), la caméra s'approche du vaisseau et le panneau
#    « To Starship Mario » / « B Back » s'ouvre ; il faut le confirmer. Le port sortait au premier A, donc au premier clic de
#    Nicolas (controls.txt : A = clic gauche). Ici : premier A, zoom sur le vaisseau ; second A, départ ; B, retour.
#    Le panneau lui-même (mise en page G2) n'est pas porté ; le zoom (distance × 0,25) est estimé sur la capture, non mesuré.
# 3. Le clic vise : le texte de Lubba dit « point at your destination and press A ». Un A avec le pointeur sur un point
#    joignable par des routes ouvertes y porte le curseur, puis choisit ce point. Sans point visé, A agit sur le curseur.
# Test : PETARI_V1_CARTE accepte en plus « IMAGE:B » et « IMAGE:Pn » (pointeur posé sur le point n, puis A).
_W = PATCHES["WorldMapV1"]["edits"]
_W += [
    (b'    f32 mV1LubbaFacteur = 0.0f;\n',
     b'    f32 mV1LubbaFacteur = 0.0f;\n'
     b'    s32 mV1Parole = 0;          // 0 : pas de dialogue ; 1 : Lubba parle (premiere ouverture) ; 2 : fini\n'
     b'    bool mV1Confirme = false;   // A sur le vaisseau : zoom et confirmation To Starship Mario\n'
     b'    f32 mV1Zoom = 0.0f;\n'
     b'    s32 v1PointVise() const;\n'
     b'    bool v1Joignable(s32 point) const;\n'),
    (b'      mV1LubbaFacteur = mV1Nouvelles ? 1.0f : (mV1LubbaFacteur',
     b'      mV1LubbaFacteur = (mV1Nouvelles && mV1Parole != 2) ? 1.0f : (mV1LubbaFacteur'),
    (b'        mV1LubbaFacteur = mV1Nouvelles ? 1.0f : 0.0f;\n',
     b'        mV1LubbaFacteur = mV1Nouvelles ? 1.0f : 0.0f;\n'
     b'        mV1Parole = mV1Nouvelles ? 1 : 0;\n'),
    (b'    *pHaut = hautVue;\n    *pFovy = c->fovy;\n',
     b'    if (mV1Zoom > 0.001f) {  // confirmation du vaisseau : la camera s\'approche du vaisseau (Dolphin ref/garde/f-p13)\n'
     b'        const f32 z = mV1Zoom;\n'
     b'        TVec3f v(pVise->x + (mV1Cible.x - pVise->x) * z, pVise->y + (mV1Cible.y - pVise->y) * z, pVise->z + (mV1Cible.z - pVise->z) * z);\n'
     b'        const f32 d = c->dist * (1.0f - 0.75f * z);\n'
     b'        pVise->set(v); pOeil->set(v.x + avant.x * d, v.y + avant.y * d, v.z + avant.z * d);\n'
     b'    }\n'
     b'    *pHaut = hautVue;\n    *pFovy = c->fovy;\n'),
    (b'    if (mCursor == cShipPoint) {\n        std::fprintf(stderr, "[v1-carte] To Starship Mario\\n");\n        mDecided = true;\n        NativeMarioFixture::v1RetourAuVaisseau();\n        return;\n    }\n',
     b'    if (mCursor == cShipPoint) {\n'
     b'        mV1Confirme = true;\n'
     b'        MR::startSystemSE("SE_SY_GALAXY_DECIDE", -1, -1);\n'
     b'        std::fprintf(stderr, "[v1-carte] vaisseau choisi : zoom, A confirme To Starship Mario, B retour\\n");\n'
     b'        return;\n'
     b'    }\n'),
    (b'    f32 x = MR::getSubPadStickX(0), y = MR::getSubPadStickY(0);\n    bool a = MR::testCorePadTriggerA(0);\n',
     b'    mV1Zoom += ((mV1Confirme ? 1.0f : 0.0f) - mV1Zoom) * 0.15f;\n'
     b'    if (mV1Parole == 1) {\n'
     b'        // Premiere ouverture : Lubba parle ; A fait avancer son texte, la carte attend la fin.\n'
     b'        // Test : PETARI_V1_CARTE="IMAGE:a" (minuscule) = un vrai appui A de manette (WPadButton, 20 images) pendant que\n'
     b'        // Lubba parle, comme le joueur qui fait defiler ses pages ; ignore une fois le dialogue fini.\n'
     b'        if (const char* script = std::getenv("PETARI_V1_CARTE")) {\n'
     b'            for (const char* p = script; p && *p;) {\n'
     b'                unsigned at = 0;\n'
     b'                if (std::sscanf(p, "%u:a", &at) == 1 && p[std::strcspn(p, ":") + 1] == 97 && unsigned(mFrame) == at) {\n'
     b'                    gV1AppuiCarteA = 20; std::fprintf(stderr, "[v1-carte] image de carte %u : appui A de manette (dialogue de Lubba)\\n", at);\n'
     b'                }\n'
     b'                p = std::strchr(p, 59);\n'
     b'                if (p) ++p;\n'
     b'            }\n'
     b'        }\n'
     b'        if (v1LubbaParler()) { mV1Parole = 2; std::fprintf(stderr, "[v1-carte] dialogue de Lubba fini, carte au joueur\\n"); }\n'
     b'        return;\n'
     b'    }\n'
     b'    f32 x = MR::getSubPadStickX(0), y = MR::getSubPadStickY(0);\n'
     b'    bool a = MR::testCorePadTriggerA(0), b = MR::testCorePadTriggerB(0);\n'
     b'    s32 vise = -2;  // -2 : lire le vrai pointeur\n'),
    (b'            else if (std::sscanf(p, "%u:A", &at) == 1 && unsigned(mFrame) == at) a = true;\n',
     b'            else if (std::sscanf(p, "%u:A", &at) == 1 && p[std::strcspn(p, ":") + 1] == 65) { if (unsigned(mFrame) == at) a = true; }\n'
     b'            else if (std::sscanf(p, "%u:B", &at) == 1 && p[std::strcspn(p, ":") + 1] == 66) { if (unsigned(mFrame) == at) b = true; }\n'
     b'            else { s32 n = -1; if (std::sscanf(p, "%u:P%d", &at, &n) == 2 && unsigned(mFrame) == at) { a = true; vise = n; } }\n'),
    (b'    if (mMoveWait == 0 && (x * x + y * y) > 0.25f) {\n',
     b'    if (mV1Confirme) {\n'
     b'        if (b) { mV1Confirme = false; MR::startSystemSE("SE_SY_GALAXY_DECIDE_CANCEL", -1, -1); std::fprintf(stderr, "[v1-carte] B : retour a la carte\\n"); }\n'
     b'        else if (a) {\n'
     b'            std::fprintf(stderr, "[v1-carte] To Starship Mario\\n");\n'
     b'            mDecided = true;\n'
     b'            NativeMarioFixture::v1RetourAuVaisseau();\n'
     b'        }\n'
     b'        return;\n'
     b'    }\n'
     b'    if (a) {\n'
     b'        if (vise == -2) vise = v1PointVise();\n'
     b'        if (vise >= 0 && vise < mPointNum && vise != mCursor) {\n'
     b'            if (v1Joignable(vise)) {\n'
     b'                if (std::fabs(mPointPos[vise].x - mPointPos[mCursor].x) > 1000.0f) mV1Gauche = mPointPos[vise].x <= mPointPos[mCursor].x;\n'
     b'                mV1Nouvelles = false;\n'
     b'                mCursor = vise;\n'
     b'                std::fprintf(stderr, "[v1-carte] pointeur : curseur point=%d %s\\n", int(mCursor), galaxyAt(mCursor));\n'
     b'            } else {\n'
     b'                std::fprintf(stderr, "[v1-carte] pointeur : point %d %s hors des routes ouvertes\\n", int(vise), galaxyAt(vise));\n'
     b'                MR::startSystemSE("SE_SY_GALAXY_DECIDE_CANCEL", -1, -1);\n'
     b'                return;\n'
     b'            }\n'
     b'        }\n'
     b'        decide();\n'
     b'        return;\n'
     b'    }\n'
     b'    if (mMoveWait == 0 && (x * x + y * y) > 0.25f) {\n'),
    (b'    if (a) decide();\n}\n',
     b'}\n'
     b'// Point sous le pointeur : le plus proche a l\'ecran, a moins de 6 % de la largeur. -1 sans pointeur ou sans point vise.\n'
     b's32 WorldMapV1::v1PointVise() const {\n'
     b'    if (!MR::isCorePadPointInScreen(0)) return -1;\n'
     b'    TVec2f ptr; MR::getCorePadPointingPosBasedOnScreen(&ptr, 0);\n'
     b'    s32 best = -1; f32 bestD = 1e30f;\n'
     b'    for (s32 p = 0; p < mPointNum; ++p) {\n'
     b'        TVec2f s; if (!MR::calcScreenPosition(&s, mPointPos[p])) continue;\n'
     b'        const f32 dx = s.x - ptr.x, dy = s.y - ptr.y, d = dx * dx + dy * dy;\n'
     b'        if (d < bestD) { bestD = d; best = p; }\n'
     b'    }\n'
     b'    const f32 seuil = 0.06f * 640.0f;  // ecran de 640 de large (repere de calcScreenPosition, a verifier dans la trace)\n'
     b'    std::fprintf(stderr, "[v1-carte] pointeur %.0f,%.0f ; point le plus proche %d a %.0f (seuil %.0f)\\n", ptr.x, ptr.y, int(best), std::sqrt(bestD), seuil);\n'
     b'    return bestD <= seuil * seuil ? best : -1;\n'
     b'}\n'
     b'// Joignable : chemin du curseur au point par des routes ouvertes (isOpenLink).\n'
     b'bool WorldMapV1::v1Joignable(s32 point) const {\n'
     b'    bool vu[cMaxPoint] = {}; s32 file[cMaxPoint]; s32 n = 0, i = 0;\n'
     b'    vu[mCursor] = true; file[n++] = mCursor;\n'
     b'    while (i < n) {\n'
     b'        const s32 c = file[i++];\n'
     b'        if (c == point) return true;\n'
     b'        for (s32 l = 0; l < mLinkNum; ++l) {\n'
     b'            const s32 o = mLinkA[l] == c ? mLinkB[l] : mLinkB[l] == c ? mLinkA[l] : -1;\n'
     b'            if (o < 0 || o >= mPointNum || vu[o] || !isOpenLink(l)) continue;\n'
     b'            vu[o] = true; file[n++] = o;\n'
     b'        }\n'
     b'    }\n'
     b'    return false;\n'
     b'}\n'),
    (b'void v1LubbaCreer();\n',
     b'void v1LubbaCreer();\nbool v1LubbaParler();\nvoid v1CarteIter(const JMapInfoIter&);\nextern unsigned gV1AppuiCarteA;\n'),
    (b'void WorldMapV1::init(const JMapInfoIter& rIter) {\n    MR::initDefaultPos(this, rIter);\n',
     b'void WorldMapV1::init(const JMapInfoIter& rIter) {\n    MR::initDefaultPos(this, rIter);\n    v1CarteIter(rIter);  // dialogue de Lubba : cree pendant le placement de la carte\n'),
]
_R = PATCHES["MiniRouteLineV1"]["edits"]
_R.append((b'void v1LubbaCreer() { sV1Lubba = new V1MiniMeister(); sV1Lubba->initCarte(); }\n',
           b'#include "Game/NPC/TalkMessageCtrl.hpp"\n'
           b'#include "Game/Util/TalkUtil.hpp"\n'
           b'static JMapInfoIter sV1CarteIter;\n'
           b'static TalkMessageCtrl* sV1LubbaPages[2] = {nullptr, nullptr};\n'
           b'void v1CarteIter(const JMapInfoIter& r) { sV1CarteIter = r; }\n'
           b'void v1LubbaCreer() {\n'
           b'    sV1Lubba = new V1MiniMeister(); sV1Lubba->initCarte();\n'
           b'    // Dialogue cree pendant le placement de la carte (iter et zone de la carte), comme les PNJ du vaisseau (initTalkCtrlDirect) ;\n'
           b'    // cree hors placement avec un iter vide, il plantait (essais t1, t2 : createFlowNodeDirect, SIGSEGV).\n'
           b'    static const char* const cPages[2] = {"WorldMapNewsStartWorld01_Flow000", "WorldMapNewsStartWorld01_Flow001"};\n'
           b'    for (s32 i = 0; i < 2; ++i) sV1LubbaPages[i] = MR::createTalkCtrlDirect(sV1Lubba, sV1CarteIter, cPages[i], TVec3f(0.0f, 150.0f, 0.0f), nullptr);\n'
           b'    std::fprintf(stderr, "[v1-carte] dialogue de Lubba prepare : %s, %s\\n", cPages[0], cPages[1]);\n'
           b'}\n'))
_R.append((b'    if (MR::isHiddenModel(sV1Lubba)) MR::showModel(sV1Lubba);\n    v1LubbaPlacer(sV1Lubba, rVaisseau, fovy, facteur);\n}\n',
           b'    if (MR::isHiddenModel(sV1Lubba)) MR::showModel(sV1Lubba);\n    v1LubbaPlacer(sV1Lubba, rVaisseau, fovy, facteur);\n}\n'
           b'// Dialogue de premiere ouverture (carte-entrees) : les deux pages du flux WorldMapNewsStartWorld01, l\'une apres l\'autre.\n'
           b'// Le dialogue force est redemande a chaque image tant qu\'il dure (TalkDirector::start) ; fin : isTalkEnd ou refus apres depart.\n'
           b'bool v1LubbaParler() {\n'
           b'    static s32 sPage = 0, sAttente = 0; static bool sParti = false, sAnnonce = false;\n'
           b'    if (!sV1Lubba || sPage >= 2) return true;\n'
           b'    TalkMessageCtrl* ctrl = sV1LubbaPages[sPage];\n'
           b'    if (!ctrl) { std::fprintf(stderr, "[v1-carte] Lubba : page %d absente\\n", int(sPage + 1)); sPage = 2; return true; }\n'
           b'    if (!sAnnonce) { sAnnonce = true; sAttente = 0; sParti = false; std::fprintf(stderr, "[v1-carte] Lubba parle : page %d\\n", int(sPage + 1)); }\n'
           b'    const bool parle = MR::tryTalkForceWithoutDemo(ctrl);\n'
           b'    if (parle && !sParti) { sParti = true; std::fprintf(stderr, "[v1-carte] Lubba : page %d ouverte\\n", int(sPage + 1)); }\n'
           b'    if (sParti && (MR::isTalkEnd(ctrl) || !parle)) {\n'
           b'        std::fprintf(stderr, "[v1-carte] Lubba : page %d fermee (%s)\\n", int(sPage + 1), parle ? "fin" : "dialogue rendu");\n'
           b'        ++sPage; sAnnonce = false;\n'
           b'        return sPage >= 2;\n'
           b'    }\n'
           b'    if (!sParti && ++sAttente > 240) {\n'
           b'        std::fprintf(stderr, "[v1-carte] Lubba : page %d non lancee apres 240 images, carte rendue au joueur\\n", int(sPage + 1));\n'
           b'        sPage = 2;\n'
           b'        return true;\n'
           b'    }\n'
           b'    return false;\n'
           b'}\n'))
# Messages de la carte : NativeLmsHolder ne chargeait aucun message pour WorldMap01Galaxy (« pas de messages de zone »),
# et creer le dialogue de Lubba plantait (createFlowNodeDirect, essai t1, SIGSEGV). Meme traitement que le vaisseau et le
# prologue : pas d'archive racine sur le disque US, donc SceneCommonMessage et les zones seules.
PATCHES["NativeLmsHolder"]["edits"] += [
    (b'    if(std::getenv("PETARI_V1")&&rootName&&std::strcmp(rootName,"IslandFleetGalaxy")&&!v1Vaisseau){',
     b'    const bool v1Carte=std::getenv("PETARI_V1")&&rootName&&!std::strcmp(rootName,"WorldMap01Galaxy");\n'
     b'    if(std::getenv("PETARI_V1")&&rootName&&std::strcmp(rootName,"IslandFleetGalaxy")&&!(v1Vaisseau||v1Carte)){'),
    (b'    if(!rootName || (std::strcmp(rootName,"IslandFleetGalaxy")&&!v1Vaisseau)) return Status::UnsupportedFile;\n',
     b'    if(!rootName || (std::strcmp(rootName,"IslandFleetGalaxy")&&!(v1Vaisseau||v1Carte))) return Status::UnsupportedFile;\n'),
    (b'    if(v1Vaisseau){ char v1Racine[96];',
     b'    if(v1Vaisseau||v1Carte){ char v1Racine[96];'),
]
# Le dialogue suit aussi la liste de scenes de TalkNodeCtrl (v1MessagesG2, prefixe pose par transfo.patch.py, elargi par
# prologue-livre) : hors liste, createFlowNodeDirect retombe sur la recherche G1 (MessageData::findNode sur nul) et plante
# (essai t3, SIGSEGV a createFlowNodeDirect + 864). La carte rejoint la liste.
_TNC = PATCHES["TalkNodeCtrl"]
_V1G2C = b'||MR::isEqualStageName("PeachCastleGalaxy"));}\n'
assert _TNC["prefix"].count(_V1G2C) == 1, "carte-entrees.patch.py : v1MessagesG2 introuvable (charger apres prologue-livre)"
_TNC["prefix"] = _TNC["prefix"].replace(_V1G2C, b'||MR::isEqualStageName("PeachCastleGalaxy")||MR::isEqualStageName("WorldMap01Galaxy"));}\n')

# Appui A de manette demande par la carte (script IMAGE:a pendant le dialogue de Lubba) : passe par le meme chemin que
# PETARI_V1_TOUCHES (trigger a la premiere image, maintien 20 images, relache), donc lu par le dialogue comme un vrai A.
PATCHES["WPadButton"]["edits"].append((
    b'    mRepeat = mTrigger;\n',
    b'    if (mPad->mChannel == 0 && gV1AppuiCarteA) {\n'
    b'        if (gV1AppuiCarteA == 20) mTrigger |= WPAD_BUTTON_A;\n'
    b'        mHold |= WPAD_BUTTON_A;\n'
    b'        if (--gV1AppuiCarteA == 0) { mHold &= ~WPAD_BUTTON_A; mRelease |= WPAD_BUTTON_A; }\n'
    b'    }\n'
    b'    mRepeat = mTrigger;\n'))
PATCHES["WPadButton"]["prefix"] = PATCHES["WPadButton"].get("prefix", b"") + b"unsigned gV1AppuiCarteA = 0;\n"
