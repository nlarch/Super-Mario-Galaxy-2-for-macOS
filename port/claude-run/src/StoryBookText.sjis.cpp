#include <cstdlib>
// Texte du livre d'histoire (prologue, V1 étape 9, lot P1), écrit d'après le DOL (exports claude-transfo/rea/p1-x1.c à p1-x4.c).
// - StoryBookText (0x804A0100..0x804A0A60) : mise en page « StoryBookText » à deux niveaux, bouton A, six nerfs.
//   Ouverture par zone (0x804A0240) : message de scène « StoryBook%03d » de la zone ; ouverture de démo (0x804A02B0) :
//   « StoryBook_%s%03d », sans zone, avec bouton A. Position d'après l'attribut du message (TalkMessageInfo +9) :
//   5 bas (TextD, TextDDemo en démo), 6 centre (TextC), 7 haut (TextU). Taille de fenêtre = nombre de lignes (WindowSize).
// - Le DOL crée StoryBookText dans StoryBookDemo::init (0x80146320) et le pilote depuis ses nerfs : attente (0x801466F0) =
//   zone StoryBookAreaText à la position du joueur ; texte (0x80146770) = ouverture au premier pas, fermeture dès que le
//   joueur n'est plus dans la même zone. Tant que le livre (lot P2) n'est pas porté, V1StoryBookTextWatcher fait ces deux nerfs.
// Nerfs (ordre de __sinit 0x804A08F0) : Appear, Wait, WaitButton, Close, PageEnd, PageNext. Le lien nerf -> fonction exe
// est déduit de leur usage (exe à 0x804A04E0, 0A10, 09D0, 0550, 05E0, 0670), les enveloppes n'ont pas été lues une à une.
// Non portés : StoryBookAreaWarp (lot P2), la variante démo n'est appelée par personne tant que les démos (lot P4) manquent.
#include <cstdio>
#include <cstring>
#include "Game/Screen/LayoutActor.hpp"
#include "Game/Screen/IconAButton.hpp"
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/NameObj/NameObj.hpp"
#include "Game/NPC/TalkMessageInfo.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/System/MessageHolder.hpp"
#include "Game/Util/AreaObjUtil.hpp"
#include "Game/Util/LayoutUtil.hpp"
#include "Game/Util/MessageUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/SystemUtil.hpp"
#include "NativeSceneMessages.hpp"

namespace MR {
    void initTagProcessorRecursive(LayoutActor*, const char*, s32);
}

class V1StoryBookText : public LayoutActor {
public:
    V1StoryBookText() : LayoutActor("StoryBookText", true), mButton(nullptr), mText(nullptr), mDemo(false) {}
    virtual void init(const JMapInfoIter& rIter);
    virtual void kill();
    void openArea(s32 index, s32 zone);
    void openDemo(const char* pDemoName, s32 index);
    void requestClose();
    void nextPage();
    bool tryWaitButton();
    bool hasNextPage() const;
    bool isWaitButton() const;
    void appearButtonOnly();
    void termButton();
    bool isButtonDead() const;
    void openTestLabel(const char* pLabel, s32 zone) { mDemo = false; openLabel(pLabel, zone); }
    void exeAppear();
    void exeWait();
    void exeWaitButton();
    void exeClose();
    void exePageEnd();
    void exePageNext();

private:
    void openLabel(const char* pLabel, s32 zone);
    void setTextAndSize();
    IconAButton* mButton;
    const PetariChar16* mText;
    bool mDemo;
};

namespace NrvV1StoryBookText {
    NEW_NERVE(V1StoryBookTextNrvAppear, V1StoryBookText, Appear);
    NEW_NERVE(V1StoryBookTextNrvWait, V1StoryBookText, Wait);
    NEW_NERVE(V1StoryBookTextNrvWaitButton, V1StoryBookText, WaitButton);
    NEW_NERVE(V1StoryBookTextNrvClose, V1StoryBookText, Close);
    NEW_NERVE(V1StoryBookTextNrvPageEnd, V1StoryBookText, PageEnd);
    NEW_NERVE(V1StoryBookTextNrvPageNext, V1StoryBookText, PageNext);
};

void V1StoryBookText::init(const JMapInfoIter& rIter) {
    initLayoutManager("StoryBookText", 2);
    mButton = MR::createAndSetupIconAButton(this, true, false);
    mButton->kill();
    MR::connectToSceneLayout(this);
    initNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvAppear));
    kill();
}

void V1StoryBookText::kill() {
    if (mButton != nullptr) mButton->kill();
    LayoutActor::kill();
}

void V1StoryBookText::openArea(s32 index, s32 zone) {
    mDemo = false;
    char label[256];
    std::snprintf(label, sizeof(label), "%s%03d", "StoryBook", int(index));
    openLabel(label, zone);
}

void V1StoryBookText::openDemo(const char* pDemoName, s32 index) {
    mDemo = true;
    char label[256];
    std::snprintf(label, sizeof(label), "%s_%s%03d", "StoryBook", pDemoName, int(index));
    openLabel(label, -1);
    NameObjFunction::requestMovementOn(mButton);
}

// Texte de la fenêtre et taille d'après le nombre de lignes : commun à l'ouverture et à la page suivante.
void V1StoryBookText::setTextAndSize() {
    MR::initTagProcessorRecursive(this, "StoryBookText", 2);
    MR::setTextBoxMessageRecursive(this, "StoryBookText", mText);
}

void V1StoryBookText::openLabel(const char* pLabel, s32 zone) {
    TalkMessageInfo info;
    NativeSceneMessages::Binding binding;
    const auto status = NativeSceneMessages::selectDirect(*MR::getGameSystemObjHolder()->mMessageHolder, zone, pLabel, binding, info);
    if (status != NativeSceneMessages::Status::Ok) {
        std::fprintf(stderr, "[v1-livre] message %s zone %d absent : %s\n", pLabel, int(zone), NativeSceneMessages::statusName(status));
        mText = nullptr;
    } else {
        mText = reinterpret_cast< const PetariChar16* >(info._0);
    }
    setTextAndSize();
    MR::hidePaneRecursive(this, "StoryBookText");
    MR::showPane(this, "StoryBookText");
    const char* place = "aucune";
    if (mText != nullptr && info.mBalloonType == 5) place = mDemo ? "TextDDemo" : "TextD";
    else if (mText != nullptr && info.mBalloonType == 6) place = "TextC";
    else if (mText != nullptr && info.mBalloonType == 7) place = "TextU";
    if (std::strcmp(place, "aucune") != 0) MR::showPaneRecursive(this, place);
    const u32 lines = MR::getTextLineNumMaxRecursive(this, "StoryBookText");
    MR::startAnimAndSetFrameAndStop(this, "WindowSize", f32(lines), 1);
    unsigned n = 0;
    if (mText != nullptr) while (mText[n] != 0) ++n;
    std::fprintf(stderr, "[v1-livre] ouvert %s zone %d : texte %u unites, place %s, %u lignes\n", pLabel, int(zone), n, place, unsigned(lines));
    setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvAppear));
    appear();
}

void V1StoryBookText::requestClose() {
    setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvClose));
}

void V1StoryBookText::nextPage() {
    mText = MR::getNextMessagePage(mText);
    setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvPageEnd));
}

bool V1StoryBookText::tryWaitButton() {
    if (!mDemo || !isNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvWait))) return false;
    setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvWaitButton));
    return true;
}

bool V1StoryBookText::hasNextPage() const {
    // Texte absent (MissingText) : pas de page suivante (vu sur p4e : SIGSEGV dans getNextMessagePage(nullptr)).
    return mText != nullptr && MR::getNextMessagePage(mText) != nullptr;
}

bool V1StoryBookText::isWaitButton() const {
    return isNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvWaitButton));
}

void V1StoryBookText::appearButtonOnly() {
    mDemo = true;
    MR::hidePaneRecursive(this, "StoryBookText");
    NameObjFunction::requestMovementOn(mButton);
    setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvWaitButton));
    appear();
}

void V1StoryBookText::termButton() {
    MR::tryRumblePadWeak(this, 0);
    mButton->term();
}

bool V1StoryBookText::isButtonDead() const {
    return MR::isDead(mButton);
}

void V1StoryBookText::exeAppear() {
    if (MR::isFirstStep(this)) { MR::startAnim(this, "Appear", 0); std::fprintf(stderr, "[v1-texte] apparition demarree\n"); }
    if (MR::isAnimStopped(this, 0)) { std::fprintf(stderr, "[v1-texte] apparu (pas %d)\n", int(getNerveStep())); setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvWait)); }
}

void V1StoryBookText::exeWait() {
    if (MR::isFirstStep(this)) MR::startAnim(this, "Wait", 0);
}

void V1StoryBookText::exeWaitButton() {
    if (MR::isFirstStep(this)) mButton->openWithoutMessage();
}

void V1StoryBookText::exeClose() {
    if (MR::isFirstStep(this)) {
        if (mDemo) {
            MR::tryRumblePadWeak(this, 0);
            mButton->term();
        }
        MR::startAnim(this, "End", 0);
    }
    if (MR::isAnimStopped(this, 0)) {
        std::fprintf(stderr, "[v1-livre] ferme\n");
        kill();
    }
}

void V1StoryBookText::exePageEnd() {
    if (MR::isFirstStep(this)) {
        if (mDemo) {
            MR::tryRumblePadVeryWeak(this, 0);
            mButton->term();
        }
        MR::startAnim(this, "End", 0);
    }
    if (MR::isAnimStopped(this, 0)) setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvPageNext));
}

void V1StoryBookText::exePageNext() {
    if (MR::isFirstStep(this)) {
        setTextAndSize();
        MR::startAnim(this, "Appear", 0);
        const u32 lines = MR::getTextLineNumMaxRecursive(this, "StoryBookText");
        MR::startAnimAndSetFrameAndStop(this, "WindowSize", f32(lines), 1);
        std::fprintf(stderr, "[v1-livre] page suivante, %u lignes\n", unsigned(lines));
    }
    if (MR::isAnimStopped(this, 0)) setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvWait));
}

// Zone StoryBookAreaText : AreaObj ordinaire (créateur AreaObj de la table G2) ; le port ne garde pas la zone de placement
// sur l'objet (champ +0xE en G2), elle est lue ici à l'init.
class V1StoryBookAreaText : public AreaObj {
public:
    V1StoryBookAreaText(const char* pName) : AreaObj(-1, pName), mZone(0) {}
    virtual void init(const JMapInfoIter& rIter) {
        AreaObj::init(rIter);
        mZone = MR::getPlacedZoneId(rIter);
        std::fprintf(stderr, "[v1-livre] zone StoryBookAreaText creee, message %d, zone %d\n", int(mObjArg0), int(mZone));
    }
    s32 mZone;
};

static bool sAreaPlaced = false;

// Nerfs « attente » et « texte » de StoryBookDemo (0x801466F0, 0x80146770), en attendant le livre du lot P2.
class V1StoryBookTextWatcher : public NameObj {
public:
    V1StoryBookTextWatcher() : NameObj("StoryBookTextWatcher"), mText(nullptr), mArea(nullptr) {}
    virtual void init(const JMapInfoIter& rIter) {
        mText = new V1StoryBookText();
        mText->initWithoutIter();
        MR::connectToSceneMapObjMovement(this);
    }
    virtual void movement() {
        // Sans zone StoryBookAreaText placée, le gestionnaire peut manquer (hors PETARI_V1) : pas de recherche
        // (vu sur d19 : getAreaObj sans gestionnaire, SIGSEGV à l'adresse 0x18).
        if (!sAreaPlaced) return;
        AreaObj* area = MR::getAreaObj("StoryBookAreaText", *MR::getPlayerPos());
        if (mArea == nullptr) {
            if (area == nullptr) return;
            mArea = static_cast< V1StoryBookAreaText* >(area);
            mText->openArea(MR::getAreaObjArg(mArea, 0), mArea->mZone);
        } else if (area != mArea) {
            mText->requestClose();
            mArea = nullptr;
        }
    }
    V1StoryBookText* mText;
    V1StoryBookAreaText* mArea;
};

static V1StoryBookTextWatcher* sWatcher = nullptr;

V1StoryBookText* getV1StoryBookText() {
    if (sWatcher == nullptr) {
        sWatcher = new V1StoryBookTextWatcher();
        sWatcher->initWithoutIter();
    }
    return sWatcher->mText;
}

NameObj* createV1StoryBookAreaText(const char* pName) {
    sAreaPlaced = true;
    getV1StoryBookText();
    return new V1StoryBookAreaText(pName);
}

// Aide de test : création à la construction de la scène (la mise en page ne peut pas être chargée en cours de partie).
void v1StoryBookTextPrepare() {
    getV1StoryBookText();
    std::fprintf(stderr, "[v1-livre] StoryBookText cree a la construction de la scene\n");
}

// Aide de test : ouvre un message de scène quelconque (étiquette et zone) dans StoryBookText, puis page suivante ou fermeture.
void v1StoryBookTextTest(const char* pLabel, s32 zone, bool open) {
    V1StoryBookText* text = getV1StoryBookText();
    if (open) {
        text->openTestLabel(pLabel, zone);
        return;
    }
    if (text->hasNextPage()) text->nextPage();
    else text->requestClose();
}

// Lot P4 : appels du livre (StoryBookDemo, fonctions publiques 0x801477D0, 0x80147800, 0x801464B0) vers le texte.
void v1StoryBookTextButtonOnly(V1StoryBookText* t) { t->appearButtonOnly(); }  // 0x804A0430
void v1StoryBookTextTermButton(V1StoryBookText* t) { t->termButton(); }        // 0x804A0490
void v1StoryBookTextKill(V1StoryBookText* t) { if (!MR::isDead(t)) t->kill(); }
void v1StoryBookTextOpenDemo(V1StoryBookText* t, const char* feuille, s32 index) { t->openDemo(feuille, index); }  // 0x804A02B0
void v1StoryBookTextClose(V1StoryBookText* t) { t->requestClose(); }                                                // 0x804A0330
void v1StoryBookTextNextPage(V1StoryBookText* t) { t->nextPage(); }                                                 // 0x804A0340
void v1StoryBookTextMouvement(V1StoryBookText* t) { NameObjFunction::requestMovementOn(t); }
bool v1StoryBookTextTryWaitButton(V1StoryBookText* t) { return t->tryWaitButton(); }                                // 0x804A0380
bool v1StoryBookTextHasNextPage(V1StoryBookText* t) { return t->hasNextPage(); }                                    // 0x804A03F0
bool v1StoryBookTextIsWaitButton(V1StoryBookText* t) { return t->isWaitButton(); }                                  // 0x804A0420
bool v1StoryBookTextIsButtonDead(V1StoryBookText* t) { return t->isButtonDead(); }                                  // 0x804A04D0
bool v1StoryBookTextIsDead(V1StoryBookText* t) { return MR::isDead(t); }
