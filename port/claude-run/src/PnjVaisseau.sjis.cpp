// Personnages du vaisseau, scénario 2 (V1 étape 8, lot C), d'après les init du DOL (exports claude-transfo/rea/lotc/) :
// chacun est un NPCActor (NPCActorCaps::setDefault puis NPCActor::initialize), avec le nom de dialogue, l'archive du modèle,
// les animations d'attente et de parole (_14 à _20) et les réactions (Spin, Trampled, Pointing, Reaction) lus dans le DOL.
// Porté : création à sa place, modèle, attente, parole près du joueur, réactions.
// Non porté (comportements propres, marqués par la trace « [v1-pnj] ... non porte ») : banque et facteur de Kinopio,
// démos de LuigiTalkNpc, étoiles de Pichan et Moc, chasse de CareTakerHunter, ressort de BombHeiRed, appétit des Tico,
// boutique de dés, liste d'étoiles. Les fonctions de branche et d'événement répondent oui (simplifié, non vu dans Dolphin).
#include <cstdio>
#include <cstring>
#include "Game/NPC/NPCActor.hpp"
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/NPC/TalkMessageFunc.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/NPCUtil.hpp"
#include "Game/Util/TalkUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/System/GameDataFunction.hpp"

namespace {
namespace {
// Valeurs provisoires de la banque : la sauvegarde G2 (solde, intérêts, drapeau de première visite) n'est pas portée.
struct V1Banque { s32 solde = 0; s32 interets = 0; s32 cumul = 0; bool premiereFaite = false; bool sauterInfo = false; bool annonce = false; };
V1Banque& v1Banque() {
    static V1Banque b;
    if (!b.annonce) { b.annonce = true; std::fprintf(stderr, "[v1-banque] valeur provisoire : solde 0, interets 0, cumul 0, premiere visite non faite (sauvegarde G2 non portee)\n"); }
    return b;
}
// Seuils lus dans le DOL : 0x8064B978 (rang, 11 entrées) et 0x8064B9A8 (solde, 6 entrées).
const s32 cV1BanqueRang[11] = {200, 500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000};
const s32 cV1BanqueSolde[6] = {0, 1000, 2000, 4000, 6000, 8000};
s32 v1BanqueRang() { s32 r = 0; for (s32 s : cV1BanqueRang) if (v1Banque().cumul >= s) ++r; return r; }
bool v1BanqueBranche(u32 arg) {
    V1Banque& b = v1Banque(); bool oui = true;
    if (arg == 0) oui = !b.premiereFaite;
    else if (arg == 1) oui = b.interets > 0;
    else if (arg == 2) oui = b.sauterInfo;
    else if (arg == 3) { const s32 r = v1BanqueRang(); oui = r < 11 && b.cumul >= cV1BanqueRang[r]; }
    else if (arg >= 10000) { const u32 k = arg - 9999; oui = b.solde >= (k < 6 ? cV1BanqueSolde[k] : 9999); }
    static u32 vus = 0; const u32 bit = arg >= 10000 ? (1u << (16 + ((arg - 10000) & 7))) : (arg < 16 ? 1u << arg : 0u);
    if (!(vus & bit)) { vus |= bit; std::fprintf(stderr, "[v1-banque] branche %u : %s\n", unsigned(arg), oui ? "oui" : "non"); }
    return oui;
}
bool v1BanqueEvenement(TalkMessageCtrl* ctrl, u32 arg) {
    V1Banque& b = v1Banque();
    if (arg == 0) {
        const s32 depot = b.premiereFaite ? b.interets : 100;
        b.solde += depot; b.interets = 0; b.premiereFaite = true;
        if (ctrl) MR::setMessageArg(ctrl, b.solde);
        std::fprintf(stderr, "[v1-banque] evenement 0 : depot %d, solde %d passe au message (valeur provisoire)\n", int(depot), int(b.solde));
    } else if (arg == 2) {
        if (ctrl) MR::setMessageArg(ctrl, b.interets);
        std::fprintf(stderr, "[v1-banque] evenement 2 : interets %d passes au message (valeur provisoire)\n", int(b.interets));
    } else if (arg == 3) {
        b.sauterInfo = true; std::fprintf(stderr, "[v1-banque] evenement 3 : informations de la banque sautees ensuite\n");
    } else if (arg == 1 || arg == 4) {
        // DOL : le premier appel lance le nerf de dépôt (1) ou de retrait (4) et renvoie faux ; vrai quand le nerf est fini.
        // exeNext ne traite donc qu'un de ces événements par image et rootNodePre résout les branches suivantes avant
        // l'ouverture du message. Nerfs non portés : fini dès l'appel suivant.
        static bool enCours[5] = {};
        if (!enCours[arg]) { enCours[arg] = true; std::fprintf(stderr, "[v1-banque] evenement %u : nerf de %s lance (animation non portee), attente d'une image\n", unsigned(arg), arg == 1 ? "depot" : "retrait"); return false; }
        enCours[arg] = false;
        std::fprintf(stderr, "[v1-banque] evenement %u : nerf fini, suite du flux\n", unsigned(arg));
    } else {
        std::fprintf(stderr, "[v1-banque] evenement %u : sans effet (DOL : vrai)\n", unsigned(arg));
    }
    return true;
}
}
struct V1PnjDef {
    const char* type;     // nom de l'objet placé
    const char* talk;     // nom passé à NPCActorCaps (préfixe du dialogue)
    const char* archive;  // archive du modèle
    const char* wait;     // _14, _18 : attente et demi-tour
    const char* turn;
    const char* talkA;    // _1C, _20 : parole
    const char* talkB;
    bool reactions;       // Spin, Trampled, Pointing, Reaction
    const char* direct;   // nullptr : dialogue de MessageId ; "" : aucun dialogue à l'init ; sinon : caps.mMessage=false puis
                          // initTalkCtrlDirect sous ce nom (KinopioBank 0x8034E2E0, TicoFatStarPiece 0x80369630)
};

// Valeurs lues dans les init du DOL (dolstr.py) ; les deux Tico et StarListBoard n'y fixent pas _14 à _20 :
// Tico : Wait et Talk de leur archive ; StarListBoard : modèle seul, sans animation.
// Moc : l'archive est donnée par un pointeur relatif à r13, non résolu ; « Moc » est supposé (Moc.arc existe).
const V1PnjDef cDefs[] = {
    {"KinopioBank", "Kinopio", "Kinopio", "Wait", "Turn", "Talk", "Talk", true, "KinopioBank"},
    {"KinopioPostman", "Kinopio", "Kinopio", "Wait", "Turn", "Talk", "Talk", true, ""},
    {"LuigiTalkNpc", "LuigiTalkNpc", "LuigiNPC", "Wait", "Turn", "Talk", "Turn", true},
    {"Pichan", "Pichan", "Pichan", "Wait", "Wait", "Talk", "Talk", true},
    {"Moc", "Moc", "Moc", "Wait", "Turn", "Talk", "Turn", true},
    {"CareTakerHunter", "CareTakerHunter", "CareTakerHunter", "BWaitStand", "BWaitStand", "BTalkHelp", "BTalkHelp", false},
    {"BombHeiRed", "BombHeiRed", "BombHeiRed", "Wait", "Turn", "Talk", "Turn", true},
    {"TicoFatStarPiece", "TicoFatStarPiece", "TicoFatStarPiece", "Wait", "Wait", "Talk", "Talk", true, "TicoFat_Request000"},
    {"TicoShopDice", "TicoShopDice", "TicoShopDice", "Wait", "Wait", "Talk", "Talk", true, "TicoShopDiceStarPiece_Request"},
    {"StarListBoard", "StarListBoard", "StarListBoard", nullptr, nullptr, nullptr, nullptr, false},
};

}  // namespace

class V1PnjVaisseau : public NPCActor {
public:
    V1PnjVaisseau(const char* pName, const V1PnjDef* pDef) : NPCActor(pName), mDef(pDef), mVus(0) {}
    virtual void init(const JMapInfoIter& rIter);
    void exeWait();
    // Les branches sont évaluées à chaque image : une seule trace par numéro de branche et par personnage.
    bool branchFunc(u32 arg) {
        if (!std::strcmp(mDef->type, "KinopioBank")) return v1BanqueBranche(arg);
        if (arg < 32 && !(mVus & (1u << arg))) { mVus |= 1u << arg; std::fprintf(stderr, "[v1-pnj] %s branche %u : oui (simplifie)\n", mDef->type, unsigned(arg)); }
        return true;
    }
    bool eventFunc(u32 arg) { if (!std::strcmp(mDef->type, "KinopioBank")) return v1BanqueEvenement(mMsgCtrl, arg); std::fprintf(stderr, "[v1-pnj] %s evenement %u (simplifie)\n", mDef->type, unsigned(arg)); return true; }
    const V1PnjDef* mDef;
    u32 mVus;
};

namespace NrvV1PnjVaisseau {
    NEW_NERVE(V1PnjVaisseauNrvWait, V1PnjVaisseau, Wait);
};

void V1PnjVaisseau::init(const JMapInfoIter& rIter) {
    NPCActorCaps caps(mDef->talk);
    caps.setDefault();
    caps.mPosition = false;
    caps.mModel = false;
    caps.mWaitNerve = GET_NERVE(V1PnjVaisseau, V1PnjVaisseauNrvWait);
    MR::initDefaultPosAndQuat(this, rIter);
    initModelManagerWithAnm(mDef->archive, nullptr, false);
    mParam._14 = mDef->wait;
    mParam._18 = mDef->turn;
    mParam._1C = mDef->talkA;
    mParam._20 = mDef->talkB;
    if (mDef->reactions) {
        _130 = "Spin";
        _134 = "Trampled";
        _138 = "Pointing";
        _13C = "Reaction";
    }
    if (mDef->direct != nullptr) caps.mMessage = false;
    initialize(rIter, caps);
    // Décalage de la bulle des dialogues directs : valeur du DOL non lue (pile), 150 au-dessus supposé.
    const char* direct = mDef->direct;
    // TicoShopDice (0x8036D020, Tico::initMessage) : Obj_arg7 vrai = prix en pièces, sinon en fragments ; Obj_arg0 = prix, argument du message.
    bool pieces = false;
    s32 prix = 0;
    if (!std::strcmp(mDef->type, "TicoShopDice")) {
        MR::getJMapInfoArg7NoInit(rIter, &pieces);
        MR::getJMapInfoArg0NoInit(rIter, &prix);
        if (pieces) direct = "TicoShopDiceCoin_Request";
    }
    if (direct != nullptr && direct[0] != 0) initTalkCtrlDirect(rIter, direct, TVec3f(0.0f, 150.0f, 0.0f), nullptr);
    if (!std::strcmp(mDef->type, "TicoShopDice") && mMsgCtrl != nullptr) MR::setMessageArg(mMsgCtrl, prix);
    if (mMsgCtrl != nullptr) {
        MR::registerBranchFunc(mMsgCtrl, TalkMessageFunc< V1PnjVaisseau >(this, &V1PnjVaisseau::branchFunc));
        MR::registerEventFunc(mMsgCtrl, TalkMessageFunc< V1PnjVaisseau >(this, &V1PnjVaisseau::eventFunc));
    }
    std::fprintf(stderr, "[v1-pnj] %s cree (modele %s), dialogue %s ; comportement propre non porte\n", mDef->type, mDef->archive,
                 mMsgCtrl != nullptr ? "oui" : "non");
    if (!std::strcmp(mDef->type, "TicoFatStarPiece")) {
        // init 0x80369630 : corps Small0 tenu a l'image 0 (rien mange), couleur Normal ; echelle 1,0 (0x8036AA20).
        MR::startBva(this, "Small0");
        MR::setBvaFrameAndStop(this, 0.0f);
        MR::startBrk(this, "Normal");
        std::fprintf(stderr, "[v1-pnj] TicoFatStarPiece : corps Small0 image 0, couleur Normal, echelle %.2f\n", mScale.x);
    }
    if (!std::strcmp(mDef->type, "KinopioPostman")) {
        // init 0x8034F300 / fn_8034F600 : sans événement de lettre ouvert (13 étoiles, table 0x806BC310), makeActorDead.
        const s32 etoiles = GameDataFunction::calcCurrentPowerStarNum();
        const s32 enfants = MR::getChildObjNum(rIter);
        if (etoiles < 13) {
            makeActorDead();
            std::fprintf(stderr, "[v1-pnj] KinopioPostman absent : %d etoiles < 13 (DOL 0x8034F600, makeActorDead) ; enfant Kinopio non cree (%d dans le placement)\n", int(etoiles), int(enfants));
        } else {
            std::fprintf(stderr, "[v1-pnj] KinopioPostman : %d etoiles, lettres et dialogues KinopioPostman* non portes\n", int(etoiles));
        }
    }
}

void V1PnjVaisseau::exeWait() {
    if (mMsgCtrl == nullptr) return;
    if (mDef->talkA != nullptr) MR::tryTalkNearPlayerAndStartTalkAction(this);
    else MR::tryTalkNearPlayer(mMsgCtrl);
}

// Le placement passe au créateur le nom japonais de l'objet : un créateur par type, indexé dans cDefs.
#define V1_PNJ(n) NameObj* createV1Pnj##n(const char* pName) { return new V1PnjVaisseau(pName, &cDefs[n]); }
V1_PNJ(0) V1_PNJ(1) V1_PNJ(2) V1_PNJ(3) V1_PNJ(4) V1_PNJ(5) V1_PNJ(6) V1_PNJ(7) V1_PNJ(8) V1_PNJ(9)
#undef V1_PNJ
