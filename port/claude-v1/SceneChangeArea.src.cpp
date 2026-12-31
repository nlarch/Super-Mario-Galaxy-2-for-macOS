// Zone de fin du prologue (village, PeachCastleTown3DZone), d'après le comportement de SceneChangeArea du DOL G2
// (0x800759B0-0x80075AA0), écrit sans transcription. Sous PETARI_V1 seulement (créateur ajouté par v1-prologue.patch.py).
// Comportement : zone ordinaire reliée à la scène ; tant qu'elle est active, si Mario est dans son volume, l'écran se ferme
// en 120 images avec capture, la sélection d'étoile de IslandFleetGalaxy est demandée, puis la zone se désactive.
#include <cstdio>
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"

namespace NativeMarioFixture { void v1AllerAuNiveau(bool selection); }

class V1SceneChangeArea : public AreaObj {
public:
    V1SceneChangeArea(const char* pName) : AreaObj(-1, pName) {}
    virtual void init(const JMapInfoIter& rIter) {
        AreaObj::init(rIter);
        MR::connectToSceneAreaObj(this);
        std::fprintf(stderr, "[v1-sequence] zone SceneChangeArea creee\n");
    }
    virtual void movement() {
        if (!mIsValid || !isInVolume(*MR::getPlayerPos())) {
            return;
        }
        MR::closeSystemWipeFadeWithCaptureScreen(120);
        std::fprintf(stderr, "[v1-sequence] fin du prologue : selection d'etoile IslandFleetGalaxy\n");
        NativeMarioFixture::v1AllerAuNiveau(true);
        invalidate();
    }
};

NameObj* createV1SceneChangeArea(const char* pName) {
    return new V1SceneChangeArea(pName);
}
