# Personnages du vaisseau : KinopioBank (banque) et KinopioPostman (facteur), d'après le DOL. Sous PETARI_V1 seulement.
# À exécuter depuis patches.py juste après claude-transfo/personnages.patch.py :
#   exec(open(str(BASE/"claude-pnj/pnj.patch.py"),encoding="utf-8").read())
# Edits sur l'unité PnjVaisseau ; claude-transfo/PnjVaisseau.src.cpp n'est pas modifié.
#
# Banque (logique reprise de claude-etape8c/lot/banque.patch.py, accord de port-messages, jamais intégrée) :
# - branchFunc__11KinopioBankFUl (0x8034EBC0) : 0 = première visite pas encore faite ; 1 = intérêts > 0 ; 2 = isFaceShipSkipBankInfo ;
#   3 = cumul >= seuil du rang (table 0x8064B978) ; >= 10000 = solde >= seuil (table 0x8064B9A8, indice arg-9999) ; autres = oui.
# - eventFunc__11KinopioBankFUl (0x8034ECF0) : 0 = dépôt de 100 à la première visite, sinon des intérêts, setMessageArg(solde) ;
#   2 = setMessageArg(intérêts) ; 3 = setFaceShipSkipBankInfo ; 1 et 4 = nerfs de dépôt et de retrait : faux au premier appel
#   (nerf lancé), vrai ensuite. Ce faux est nécessaire : sans lui, exeNext enchaîne les événements 1 et 4 dans la même image, s'arrête sur
#   la branche du solde (nœud 17) et rouvre la question (index 3), puis exeSlct plante sur un nœud nul (vu sur le build p1).
#   Animations de dépôt et de retrait non portées.
# - Le choix « dépôt ou retrait » (KinopioBank index 3) se fait au pointeur puis A, comme dans le jeu (ButtonPaneController::trySelect,
#   0x804616F0) : un test qui n'appuie que sur A reste sur le choix ; ce n'est pas un blocage du port.
# - Sauvegarde G2 de la banque non portée : valeurs provisoires (solde 0, intérêts 0, cumul 0), tracées « [v1-banque] valeur provisoire ».
#
# Facteur (init__14KinopioPostmanFRC12JMapInfoIter 0x8034F300, fn_8034F600, fn_8035AEA0, table PostmanEvent 0x806BC310) :
# - Le facteur n'existe que si l'événement de lettre 0 est ouvert : entrée 0 de la table = calcCurrentPowerStarNum() >= 13
#   (fn_8035B2B0, champs 0, -1, 13). Sinon init finit par makeActorDead (entrée virtuelle 0x38) : pas de facteur au vaisseau.
# - Son interrupteur A (1000) fait alors apparaître son objet enfant « Kinopio » (listenStageSwitchOnA, fn_8034FA60) : un Toad ordinaire.
#   Enfant non créé ici : tracé avec le nombre d'enfants lus dans le placement.
# - À 13 étoiles et plus (hors V1) : lettres, sept dialogues KinopioPostman* et démos non portés, tracé.
_BANQUE = (
    b'namespace {\n'
    b'// Valeurs provisoires de la banque : la sauvegarde G2 (solde, int\xc3\xa9r\xc3\xaats, drapeau de premi\xc3\xa8re visite) n\'est pas port\xc3\xa9e.\n'
    b'struct V1Banque { s32 solde = 0; s32 interets = 0; s32 cumul = 0; bool premiereFaite = false; bool sauterInfo = false; bool annonce = false; };\n'
    b'V1Banque& v1Banque() {\n'
    b'    static V1Banque b;\n'
    b'    if (!b.annonce) { b.annonce = true; std::fprintf(stderr, "[v1-banque] valeur provisoire : solde 0, interets 0, cumul 0, premiere visite non faite (sauvegarde G2 non portee)\\n"); }\n'
    b'    return b;\n'
    b'}\n'
    b'// Seuils lus dans le DOL : 0x8064B978 (rang, 11 entr\xc3\xa9es) et 0x8064B9A8 (solde, 6 entr\xc3\xa9es).\n'
    b'const s32 cV1BanqueRang[11] = {200, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000};\n'
    b'const s32 cV1BanqueSolde[6] = {0, 1000, 2000, 4000, 6000, 8000};\n'
    b's32 v1BanqueRang() { s32 r = 0; for (s32 s : cV1BanqueRang) if (v1Banque().cumul >= s) ++r; return r; }\n'
    b'bool v1BanqueBranche(u32 arg) {\n'
    b'    V1Banque& b = v1Banque(); bool oui = true;\n'
    b'    if (arg == 0) oui = !b.premiereFaite;\n'
    b'    else if (arg == 1) oui = b.interets > 0;\n'
    b'    else if (arg == 2) oui = b.sauterInfo;\n'
    b'    else if (arg == 3) { const s32 r = v1BanqueRang(); oui = r < 11 && b.cumul >= cV1BanqueRang[r]; }\n'
    b'    else if (arg >= 10000) { const u32 k = arg - 9999; oui = b.solde >= (k < 6 ? cV1BanqueSolde[k] : 9999); }\n'
    b'    static u32 vus = 0; const u32 bit = arg >= 10000 ? (1u << (16 + ((arg - 10000) & 7))) : (arg < 16 ? 1u << arg : 0u);\n'
    b'    if (!(vus & bit)) { vus |= bit; std::fprintf(stderr, "[v1-banque] branche %u : %s\\n", unsigned(arg), oui ? "oui" : "non"); }\n'
    b'    return oui;\n'
    b'}\n'
    b'bool v1BanqueEvenement(TalkMessageCtrl* ctrl, u32 arg) {\n'
    b'    V1Banque& b = v1Banque();\n'
    b'    if (arg == 0) {\n'
    b'        const s32 depot = b.premiereFaite ? b.interets : 100;\n'
    b'        b.solde += depot; b.interets = 0; b.premiereFaite = true;\n'
    b'        if (ctrl) MR::setMessageArg(ctrl, b.solde);\n'
    b'        std::fprintf(stderr, "[v1-banque] evenement 0 : depot %d, solde %d passe au message (valeur provisoire)\\n", int(depot), int(b.solde));\n'
    b'    } else if (arg == 2) {\n'
    b'        if (ctrl) MR::setMessageArg(ctrl, b.interets);\n'
    b'        std::fprintf(stderr, "[v1-banque] evenement 2 : interets %d passes au message (valeur provisoire)\\n", int(b.interets));\n'
    b'    } else if (arg == 3) {\n'
    b'        b.sauterInfo = true; std::fprintf(stderr, "[v1-banque] evenement 3 : informations de la banque sautees ensuite\\n");\n'
    b'    } else if (arg == 1 || arg == 4) {\n'
    b'        // DOL : le premier appel lance le nerf de d\xc3\xa9p\xc3\xb4t (1) ou de retrait (4) et renvoie faux ; vrai quand le nerf est fini.\n'
    b'        // exeNext ne traite donc qu\'un de ces \xc3\xa9v\xc3\xa9nements par image et rootNodePre r\xc3\xa9sout les branches suivantes avant\n'
    b'        // l\'ouverture du message. Nerfs non port\xc3\xa9s : fini d\xc3\xa8s l\'appel suivant.\n'
    b'        static bool enCours[5] = {};\n'
    b'        if (!enCours[arg]) { enCours[arg] = true; std::fprintf(stderr, "[v1-banque] evenement %u : nerf de %s lance (animation non portee), attente d\'une image\\n", unsigned(arg), arg == 1 ? "depot" : "retrait"); return false; }\n'
    b'        enCours[arg] = false;\n'
    b'        std::fprintf(stderr, "[v1-banque] evenement %u : nerf fini, suite du flux\\n", unsigned(arg));\n'
    b'    } else {\n'
    b'        std::fprintf(stderr, "[v1-banque] evenement %u : sans effet (DOL : vrai)\\n", unsigned(arg));\n'
    b'    }\n'
    b'    return true;\n'
    b'}\n'
    b'}\n'
)
_FACTEUR = (
    b'    if (!std::strcmp(mDef->type, "KinopioPostman")) {\n'
    b'        // init 0x8034F300 / fn_8034F600 : sans \xc3\xa9v\xc3\xa9nement de lettre ouvert (13 \xc3\xa9toiles, table 0x806BC310), makeActorDead.\n'
    b'        const s32 etoiles = GameDataFunction::calcCurrentPowerStarNum();\n'
    b'        const s32 enfants = MR::getChildObjNum(rIter);\n'
    b'        if (etoiles < 13) {\n'
    b'            makeActorDead();\n'
    b'            std::fprintf(stderr, "[v1-pnj] KinopioPostman absent : %d etoiles < 13 (DOL 0x8034F600, makeActorDead) ; enfant Kinopio non cree (%d dans le placement)\\n", int(etoiles), int(enfants));\n'
    b'        } else {\n'
    b'            std::fprintf(stderr, "[v1-pnj] KinopioPostman : %d etoiles, lettres et dialogues KinopioPostman* non portes\\n", int(etoiles));\n'
    b'        }\n'
    b'    }\n'
)
PATCHES["PnjVaisseau"]["edits"] += [
    (b'#include "Game/Util/JMapUtil.hpp"\n',
     b'#include "Game/Util/JMapUtil.hpp"\n#include "Game/Util/SceneUtil.hpp"\n#include "Game/System/GameDataFunction.hpp"\n'),
    (b'struct V1PnjDef {\n', _BANQUE + b'struct V1PnjDef {\n'),
    (b'    bool branchFunc(u32 arg) {\n',
     b'    bool branchFunc(u32 arg) {\n        if (!std::strcmp(mDef->type, "KinopioBank")) return v1BanqueBranche(arg);\n'),
    (b'    bool eventFunc(u32 arg) { std::fprintf(stderr, "[v1-pnj] %s evenement %u (simplifie)\\n", mDef->type, unsigned(arg)); return true; }\n',
     b'    bool eventFunc(u32 arg) { if (!std::strcmp(mDef->type, "KinopioBank")) return v1BanqueEvenement(mMsgCtrl, arg);'
     b' std::fprintf(stderr, "[v1-pnj] %s evenement %u (simplifie)\\n", mDef->type, unsigned(arg)); return true; }\n'),
    (b'                 mMsgCtrl != nullptr ? "oui" : "non");\n}\n',
     b'                 mMsgCtrl != nullptr ? "oui" : "non");\n' + _FACTEUR + b'}\n'),
]
