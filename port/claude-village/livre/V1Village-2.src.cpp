// Version 2 (8 novembre, après la démo MeetKoopa de port-messages) : les copies du placement donnent leur cible aux cristaux
// de la démo puis restent mortes ; table de test remise à zéro hors du prologue.
// V1, étape 9, lot P5 : objets du village du prologue (PeachCastleTown3DZone). Sous PETARI_V1 seulement.
// Code Mac écrit d'après le comportement observé dans Dolphin (captures e07-e12) et la lecture du DOL G2 (Ghidra,
// claude-village/ghidra/l1.c, l2.c, l3.c), sans transcription. Créateurs ajoutés par claude-village/village.patch.py.
//
// - KoopaAssaultFallObj (DOL 0x8013F6B0-0x8013FAE0) : cristal (modèle CrystalCageS) qui tombe du ciel pendant l'attaque.
//   Créé mort ; appear() le place 6000 au-dessus de son point (axe haut local), il descend en 90 images (ease-in) avec
//   l'effet « Blur » et le son « FallStart », puis se cache et joue le bris (modèle CrystalCageSBreak, action « Break »),
//   puis meurt. Aucune réaction au joueur (le vtable G2 garde les messages de LiveActor).
//   Dans G2, les 5 cristaux sont des enfants de MeetKoopaDemoObj (GeneratorID 54) : la démo en fait tomber un toutes
//   les 30 images (au hasard, 1 chance sur 20, puis le premier libre). Cette démo est le lot de port-messages ; elle
//   appelle v1VillageCreerChute(iter, index) puis appear(). Aide de test : PETARI_V1_VILLAGE_CHUTE=IMAGE fait tomber les cristaux créés
//   par le placement, un toutes les 30 images à partir de l'image IMAGE de la scène.
// - PeachCastleMeteor -> SimpleMapObjWithEffect (ProductMapObjDataTable) : SimpleMapObj dont l'effet au nom de l'objet
//   est émis quand la caméra est à moins de 100000 et coupé au-delà ; le météore ne se coupe jamais (clipping invalide).
// - PoleTreeA -> Pole (table du DOL) : G2 fixe la hauteur des arbres (PoleTreeA 800, PoleTreeB 900) au lieu de
//   100 x échelle. Le reste est le Pole du port (G1). Écart : son « PoleTree », caméra d'arbre et veille SW_AWAKE non portés.
#include <cstdio>
#include <cstdlib>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/MapObj/SimpleMapObj.hpp"
#include "Game/Ride/Pole.hpp"
#include "Game/Util.hpp"

namespace {
    const f32 cFallHeight = 6000.0f;  // r2-0x54B0
    const s32 cFallSteps = 90;        // isStep 0x5A
    const f32 cEffectCameraDist = 100000.0f;  // r2-0x6EC
}

class V1KoopaAssaultFallObj : public LiveActor {
public:
    V1KoopaAssaultFallObj(const char* pName) : LiveActor(pName), mTarget(0.0f, 0.0f, 0.0f), mBreakModel(nullptr) {}
    virtual void init(const JMapInfoIter& rIter) override;
    virtual void appear() override;
    virtual void makeActorDead() override;
    void exeFall();
    void exeBreak();
    void calcStart(TVec3f* pStart) const;

    TVec3f mTarget;
    ModelObj* mBreakModel;
};

namespace NrvV1KoopaAssaultFallObj {
    NEW_NERVE(V1KoopaAssaultFallObjNrvFall, V1KoopaAssaultFallObj, Fall);
    NEW_NERVE(V1KoopaAssaultFallObjNrvBreak, V1KoopaAssaultFallObj, Break);
};  // namespace NrvV1KoopaAssaultFallObj

static V1KoopaAssaultFallObj* sV1Chutes[8];
static s32 sV1NbChutes = 0;
// Vrai quand MeetKoopaDemoObj a créé ses 5 cristaux (v1VillageCreerChute). Dans le jeu, les lignes GeneratorID 54 du
// placement sont ces enfants ; le placement du port les crée en plus par l'usine : ces copies restent mortes.
static bool sV1ChutesParDemo = false;
static bool sV1CreationParDemo = false;
static s32 sV1NbCopies = 0;

void V1KoopaAssaultFallObj::calcStart(TVec3f* pStart) const {
    TVec3f up;
    MR::calcUpVec(&up, this);
    pStart->set(mTarget);
    pStart->x += up.x * cFallHeight;
    pStart->y += up.y * cFallHeight;
    pStart->z += up.z * cFallHeight;
}

void V1KoopaAssaultFallObj::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    mScale.set(2.0f, 2.0f, 2.0f);  // r2-0x54C0
    mTarget.set(mPosition);
    initModelManagerWithAnm("CrystalCageS", nullptr, false);
    MR::connectToSceneMapObj(this);
    initEffectKeeper(0, "CrystalCageS", false);
    initSound(4, false);
    MR::setClippingTypeSphere(this, 300.0f);
    calcStart(&mPosition);
    mBreakModel = MR::createModelObjMapObjStrongLight("クッパ襲撃落下オブジェ壊れモデル", "CrystalCageSBreak", nullptr);
    mBreakModel->initWithoutIter();
    mBreakModel->mPosition.set(mTarget);
    mBreakModel->mRotation.set(mRotation);
    mBreakModel->makeActorDead();
    initNerve(&NrvV1KoopaAssaultFallObj::V1KoopaAssaultFallObjNrvFall::sInstance);
    if (!sV1CreationParDemo && sV1ChutesParDemo) {
        // MR::initChildObj du port ne retrouve pas la ligne de l'enfant : les cristaux de la démo sont créés en 0,0,0
        // (sonde v3-village, c188 de 11:08). La copie n° k du placement (l_id 110-114, même ordre) donne sa cible à
        // l'enfant n° k, puis reste morte : il n'y a que 5 cristaux, comme dans le jeu.
        s32 k = sV1NbCopies++;
        if (k < sV1NbChutes) {
            V1KoopaAssaultFallObj* e = sV1Chutes[k];
            e->mTarget.set(mTarget);
            e->mRotation.set(mRotation);
            e->calcStart(&e->mPosition);
            e->mBreakModel->mPosition.set(mTarget);
            e->mBreakModel->mRotation.set(mRotation);
        }
        std::fprintf(stderr, "[v1-village] KoopaAssaultFallObj du placement : cible %.0f,%.0f,%.0f donnee au cristal %d de MeetKoopaDemoObj\n",
                     mTarget.x, mTarget.y, mTarget.z, int(k));
        makeActorDead();
        return;
    }
    if (sV1NbChutes < 8) {
        sV1Chutes[sV1NbChutes++] = this;
    }
    std::fprintf(stderr, "[v1-village] KoopaAssaultFallObj cree%s, cible %.0f,%.0f,%.0f\n", sV1CreationParDemo ? " par MeetKoopaDemoObj" : "",
                 mTarget.x, mTarget.y, mTarget.z);
    makeActorDead();
}

void V1KoopaAssaultFallObj::appear() {
    calcStart(&mPosition);
    LiveActor::appear();
    MR::showModel(this);
    MR::invalidateClipping(this);
    setNerve(&NrvV1KoopaAssaultFallObj::V1KoopaAssaultFallObjNrvFall::sInstance);
    std::fprintf(stderr, "[v1-village] chute d'un cristal vers %.0f,%.0f,%.0f\n", mTarget.x, mTarget.y, mTarget.z);
}

void V1KoopaAssaultFallObj::makeActorDead() {
    if (mBreakModel != nullptr) {
        mBreakModel->makeActorDead();
    }
    LiveActor::makeActorDead();
}

void V1KoopaAssaultFallObj::exeFall() {
    if (MR::isFirstStep(this)) {
        // Son d'action « FallStart » (startActionSound du DOL) : absent du moteur G1, non porté.
        MR::emitEffect(this, "Blur");
    }
    TVec3f start;
    calcStart(&start);
    f32 rate = MR::calcNerveEaseInRate(this, cFallSteps);
    MR::vecBlend(start, mTarget, &mPosition, rate);
    if (MR::isStep(this, cFallSteps)) {
        MR::deleteEffect(this, "Blur");
        setNerve(&NrvV1KoopaAssaultFallObj::V1KoopaAssaultFallObjNrvBreak::sInstance);
    }
}

void V1KoopaAssaultFallObj::exeBreak() {
    if (MR::isFirstStep(this)) {
        MR::hideModel(this);
        mBreakModel->appear();
        MR::invalidateClipping(mBreakModel);
        MR::startAction(mBreakModel, "Break");
        std::fprintf(stderr, "[v1-village] cristal brise en %.0f,%.0f,%.0f\n", mTarget.x, mTarget.y, mTarget.z);
    }
    if (MR::isActionEnd(mBreakModel)) {
        MR::validateClipping(this);
        kill();
    }
}

// Pour MeetKoopaDemoObj (port-messages) : crée le cristal enfant n° index, comme init de MeetKoopaDemoObj (0x8013EFD0)
// avec MR::initChildObj(chute, iter du parent, index). Le cristal est créé mort ; appear() le fait tomber.
LiveActor* v1VillageCreerChute(const JMapInfoIter& rParent, int index) {
    if (index == 0) {
        sV1NbChutes = 0;
        sV1NbCopies = 0;
    }
    sV1ChutesParDemo = true;
    sV1CreationParDemo = true;
    V1KoopaAssaultFallObj* p = new V1KoopaAssaultFallObj("クッパ襲撃落下オブジェ");
    MR::initChildObj(p, rParent, index);
    sV1CreationParDemo = false;
    return p;
}

// Aide de test : fait tomber les cristaux du placement, un toutes les 30 images à partir de l'image donnée.
void v1VillageChuteTest(u32 image) {
    static const char* env = std::getenv("PETARI_V1_VILLAGE_CHUTE");
    if (env == nullptr) {
        return;
    }
    u32 debut = (u32)std::atoi(env);
    if (image < debut || (image - debut) % 30 != 0) {
        return;
    }
    s32 i = (s32)((image - debut) / 30);
    if (i < sV1NbChutes && MR::isDead(sV1Chutes[i])) {
        sV1Chutes[i]->appear();
    }
}

// Hors de la scène du prologue : oublie les cristaux (acteurs détruits avec la scène).
void v1VillageOublierChutes() {
    sV1NbChutes = 0;
    sV1NbCopies = 0;
    sV1ChutesParDemo = false;
}

NameObj* createV1KoopaAssaultFallObj(const char* pName) {
    return new V1KoopaAssaultFallObj(pName);
}

class V1SimpleMapObjWithEffect : public SimpleMapObj {
public:
    V1SimpleMapObjWithEffect(const char* pName) : SimpleMapObj(pName) {}
    virtual void init(const JMapInfoIter& rIter) override {
        SimpleMapObj::init(rIter);
        if (MR::isEqualString("PeachCastleMeteor", mObjectName)) {
            MR::invalidateClipping(this);
        }
        std::fprintf(stderr, "[v1-village] %s cree (effet %s)\n", mObjectName,
                     MR::isExistEffectKeeper(this) && MR::isRegisteredEffect(this, mObjectName) ? "oui" : "non");
    }
    virtual void control() override {
        SimpleMapObj::control();
        if (!MR::isExistEffectKeeper(this) || !MR::isRegisteredEffect(this, mObjectName)) {
            return;
        }
        f32 dist = MR::calcCameraDistanceZ(mPosition);
        if (!MR::isEffectValid(this, mObjectName)) {
            if (dist <= cEffectCameraDist) {
                MR::emitEffect(this, mObjectName);
            }
        } else if (dist > cEffectCameraDist) {
            MR::deleteEffect(this, mObjectName);
        }
    }
};

NameObj* createV1SimpleMapObjWithEffect(const char* pName) {
    return new V1SimpleMapObjWithEffect(pName);
}

class V1PoleTree : public Pole {
public:
    V1PoleTree(const char* pName) : Pole(pName) {}
    virtual void init(const JMapInfoIter& rIter) override {
        Pole::init(rIter);
        const char* name = nullptr;
        MR::getObjectName(&name, rIter);
        mHeight = MR::isEqualString(name, "PoleTreeB") ? 900.0f : 800.0f;
        mTopPos.set(mUp);
        mTopPos.scale(mHeight);
        mTopPos.add(mBasePos);
        mCenterPos.set(mUp);
        mCenterPos.scale(mHeight / 2.0f);
        mCenterPos.add(mBasePos);
        MR::setClippingTypeSphere(this, mHeight / 2.0f, &mCenterPos);
        std::fprintf(stderr, "[v1-village] %s cree, hauteur %.0f\n", name, mHeight);
    }
};

NameObj* createV1PoleTree(const char* pName) {
    return new V1PoleTree(pName);
}
