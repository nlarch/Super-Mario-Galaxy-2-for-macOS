# Prologue, démo « スピンドライバ初出 » (groupe RideSpinDriver, PeachCastleTown3DZone), 11 novembre 2026, débrief de Nicolas
# sur c200 : juste avant l'étoile qui projette Mario, une animation manque, ce qui donne un saut brusque.
# À charger après claude-tico/tico.patch.py (source RUN/tico/Tico.src.cpp). Ne modifie aucun fichier livré ; n'ajoute que des
# edits à PATCHES["Tico"], actifs seulement sous PETARI_V1.
# Preuve (DOL, init de Tico, claude-rea/tico/tico-lisible.txt l. 219-235) : pour un Tico de comportement 2 (Tico de démo),
#   - identifiant de démo 0 : inscription par 0x800209B0 (comme Bowser) : animation ET caméra de démo « DemoRideSpinDriver »
#     (Tico.arc : DemoRideSpinDriver.bck, .bva, .canm), démo « スピンドライバ初出 » ;
#   - autre identifiant : initTalkAnimDemoCast « DemoRideSpinDriverBlue » (animation seule) ;
#   - puis un bébé Tico « デモ用ベビチコ » (TicoBaby, TicoBabyAnim) créé mort, inscrit avec « DemoRideSpinDriver ».
# Le port n'inscrivait pas du tout les Tico de comportement 2 (pas de tryRegisterDemoCast) : la fiche Action les faisait
# apparaître sans animation de démo ni caméra, puis l'étoile surgissait (partie 黄チコ変身, pas 90) sans la transformation.
# Supposé : createDemoObjWithAnimArc (non lu) remplacé par un acteur simple, comme V1DemoModel de MeetKoopaDemoObj.
_T = PATCHES["Tico"]
_T["prefix"] = _T.get("prefix", b"") + b"#include <cstdio>\n#include <cstdlib>\n#include \"Game/Util/DemoUtil.hpp\"\n#include \"Game/Util/JMapUtil.hpp\"\n"
_T["edits"] += [
    (b'void Tico::init(const JMapInfoIter& rIter) {\n',
     b'namespace {\n'
     b'    // demo "spin driver, premiere apparition" (SJIS)\n'
     b'    const char cV1DemoSpin[] = "\\203\\130\\203\\163\\203\\223\\203\\150\\203\\211\\203\\103\\203\\157\\217\\211\\217\\157";\n'
     b'    // Acteur de demo simple (a la place de MR::createDemoObjWithAnimArc du G2, non lu).\n'
     b'    class V1TicoDemoBaby : public LiveActor {\n'
     b'    public:\n'
     b'        V1TicoDemoBaby() : LiveActor("\\203\\146\\203\\202\\227\\160\\203\\170\\203\\162\\203\\140\\203\\122") {}  // bebe Tico de demo (SJIS)\n'
     b'        virtual void init(const JMapInfoIter&) {\n'
     b'            initModelManagerWithAnm("TicoBaby", "TicoBabyAnim", false);\n'
     b'            MR::connectToSceneNpc(this);\n'
     b'            initEffectKeeper(0, nullptr, false);\n'
     b'            initSound(4, false);\n'
     b'            MR::invalidateClipping(this);\n'
     b'            makeActorDead();\n'
     b'        }\n'
     b'    };\n'
     b'}\n\n'
     b'void Tico::init(const JMapInfoIter& rIter) {\n'),
    (b'    if (_15C != 2) {\n        MR::tryRegisterDemoCast(this, rIter);\n    }\n',
     b'    if (_15C != 2) {\n        MR::tryRegisterDemoCast(this, rIter);\n    }\n'
     b'    else if (std::getenv("PETARI_V1")) {   // init de Tico (DOL), comportement 2 : Tico de la demo RideSpinDriver\n'
     b'        const s32 v1Cast = MR::getDemoCastID(rIter);\n'
     b'        bool v1Cam = false;\n'
     b'        if (v1Cast == 0) {   // 0x800209B0 : animation et camera de demo\n'
     b'            MR::registerDemoCast(this, cV1DemoSpin, rIter);\n'
     b'            v1Cam = DemoFunction::tryCreateDemoTalkAnimCtrlForSceneDirect(this, cV1DemoSpin, rIter, "DemoRideSpinDriver", nullptr, 0, 0);\n'
     b'        } else {\n'
     b'            MR::initTalkAnimDemoCast(this, rIter, cV1DemoSpin, "DemoRideSpinDriverBlue");\n'
     b'        }\n'
     b'        V1TicoDemoBaby* v1Baby = new V1TicoDemoBaby();\n'
     b'        v1Baby->initWithoutIter();\n'
     b'        v1Baby->mPosition.set(mPosition);\n'
     b'        MR::initTalkAnimDemoCast(v1Baby, rIter, cV1DemoSpin, "DemoRideSpinDriver");\n'
     b'        std::fprintf(stderr, "[v1-tico-spin] Tico de demo id=%d inscrit (%s), camera de demo : %s ; bebe Tico inscrit\\n",\n'
     b'                     int(v1Cast), v1Cast == 0 ? "DemoRideSpinDriver" : "DemoRideSpinDriverBlue", v1Cam ? "oui" : "non");\n'
     b'    }\n'),
]
