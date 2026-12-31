# LiftFlower complet d'apres 0x802C3830-0x802C40C0. Execute apres audio2_patch.py (voir objets/RAPPORT.md).
PATCHES["LiftFlower"]["edits"] += [
    (b'#include "Game/Util/ObjUtil.hpp"\n', b'#include "Game/Util/ObjUtil.hpp"\n#include "Game/Util/ActorShadowUtil.hpp"\n#include "Game/LiveActor/ModelObj.hpp"\n'),
    (b'    f32 mHeight;\n    s32 mWait;\n', b'    f32 mHeight;\n    s32 mWait;\n    TPos3f mFrameMtx;\n'),
    # 0x802C3A20 : attente de arg1 + 60 images.
    (b'    return MR::isGreaterStep(this, duration);\n', b'    return MR::isGreaterStep(this, duration + 60);\n'),
    # 0x802C3C60 : son aux images 10, 38 et 66.
    (b'    if (MR::isFirstStep(this)) { MR::startAction(this, "DisappearSign"); AudG2ActionSound(this, "DisappearSign"); }\n',
     b'    if (MR::isFirstStep(this)) MR::startAction(this, "DisappearSign");\n'
     b'    if (MR::isStep(this, 10) || MR::isStep(this, 38) || MR::isStep(this, 66)) AudG2ActionSound(this, "DisappearSign");\n'),
    # 0x802C38A0 : cadre fixe sur la matrice de depart, ombre de Shadow.bcsv.
    (b'    initNerve(GET_NERVE(LiftFlower, LiftFlowerNrvWaitStart));\n',
     b'    mFrameMtx.setInline(getBaseMtx());\n'
     b'    MR::createModelObjMapObj("LiftFlowerFrame", "LiftFlowerFrame", mFrameMtx.toMtxPtr())->makeActorAppeared();\n'
     b'    MR::initShadowFromCSV(this, "Shadow");\n'
     b'    MR::excludeCalcShadowToMyCollision(this, nullptr);\n'
     b'    std::fprintf(stderr, "[diag-obj] LiftFlower %.0f %.0f %.0f h=%.0f\\n", mPosition.x, mPosition.y, mPosition.z, mHeight);\n'
     b'    initNerve(GET_NERVE(LiftFlower, LiftFlowerNrvWaitStart));\n'),
]
PATCHES["NameObjFactory"]["edits"].append((
    b'                pCollector->addArchive("YoshiFruitStem");\n',
    b'                pCollector->addArchive("YoshiFruitStem");\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "LiftFlower")) pCollector->addArchive("LiftFlowerFrame");\n'))
