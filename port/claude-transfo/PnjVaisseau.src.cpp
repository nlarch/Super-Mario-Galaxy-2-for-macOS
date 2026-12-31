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

namespace {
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
        if (arg < 32 && !(mVus & (1u << arg))) { mVus |= 1u << arg; std::fprintf(stderr, "[v1-pnj] %s branche %u : oui (simplifie)\n", mDef->type, unsigned(arg)); }
        return true;
    }
    bool eventFunc(u32 arg) { std::fprintf(stderr, "[v1-pnj] %s evenement %u (simplifie)\n", mDef->type, unsigned(arg)); return true; }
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
