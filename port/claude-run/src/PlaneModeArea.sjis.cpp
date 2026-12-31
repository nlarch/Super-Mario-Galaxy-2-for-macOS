// Zone de mode 2D du prologue (livre, PeachCastle2DZone et PeachCastle2DTicoMeetsZone), sous PETARI_V1.
// Constaté dans le DOL G2 : le type placé s'appelle PlaneModeArea (créateur AreaObj de la table 0x80649970), mais
// Mario::check2DMode (0x803A4A70) et MR::isInPlaneModeCube (0x800629F0) cherchent les zones du gestionnaire
// « PlaneModeCube ». Le lien exact entre les deux noms n'est pas lu ; ici, la zone placée rejoint ce gestionnaire,
// déjà présent dans le port, pour que le déplacement 2D hérité de G1 s'applique quand Mario y entre.
//
// Changement de zone 2D (page 1 -> page 2 par StoryBookAreaWarp). Constaté dans le DOL G2 : check2DMode garde la zone
// courante et recalcule l'ancrage du plan (position de Mario, axe Z de la zone, centre de la zone) dès que la zone change.
// Le check2DMode du port (G1) ne le recalcule qu'à l'entrée en 2D depuis la 3D. Au passage de page, Mario reste en 2D,
// garde l'ancrage de la page 1 (z 66010) et glisse en z sur la page 2 jusqu'à tomber du sol (sonde s2d-p2, v9w).
// Ici, quand Mario est en 2D dans cette zone avec l'ancrage d'une autre zone, l'ancrage est refait comme à l'entrée en 2D
// du port (mêmes trois membres de Mario). Écrit d'après le comportement, pas recopié du DOL.
#include <cstdio>
#include <cstdlib>
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/Util/AreaObjUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Player/MarioAccess.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/Mario.hpp"

class V1PlaneModeArea : public AreaObj {
public:
    V1PlaneModeArea(const char* pName) : AreaObj(-1, pName) {}
    virtual void init(const JMapInfoIter& rIter) {
        AreaObj::init(rIter);
        std::fprintf(stderr, "[v1-2d] zone PlaneModeArea creee (gestionnaire PlaneModeCube)\n");
        MR::connectToSceneAreaObj(this);
    }
    virtual void movement() {
        const TVec3f& p = *MR::getPlayerPos();
        MarioActor* acteur = MarioAccess::getPlayerActor();
        Mario* mario = acteur ? acteur->getMario() : nullptr;
        if (mario && mario->getMovementStates()._37 && MR::getAreaObj("PlaneModeCube", p) == this) {
            TVec3f centre;
            MR::calcCubePos(this, &centre);
            if (centre.x != mario->_694.x || centre.y != mario->_694.y || centre.z != mario->_694.z) {
                TVec3f rotation;
                MR::calcCubeRotate(this, &rotation);
                mario->_688 = p;
                MR::getRotatedAxisZ(&mario->_6A0, rotation);
                mario->_694 = centre;
                std::fprintf(stderr, "[v1-2d] plan 2D rattache a la zone n.%d (centre %.0f,%.0f,%.0f), Mario en %.0f,%.0f,%.0f\n",
                             mV1No, centre.x, centre.y, centre.z, p.x, p.y, p.z);
            }
        }
        // Trace de test (PETARI_V1_TRACE_2D) : entrée et sortie de Mario, et validité de la zone, à chaque changement.
        if (!std::getenv("PETARI_V1_TRACE_2D")) return;
        const int plan = (mario && mario->getMovementStates()._37) ? 4 : 0;
        const int etat = plan | (mIsValid ? 2 : 0) | (isInVolume(p) ? 1 : 0);
        if (etat != mV1Etat) {
            std::fprintf(stderr, "[v1-2d] zone 2D n.%d : valide=%d, mario dedans=%d, mario en 2D=%d, en %.0f,%.0f,%.0f\n",
                         mV1No, (etat >> 1) & 1, etat & 1, etat >> 2, p.x, p.y, p.z);
            mV1Etat = etat;
        }
    }
    int mV1Etat = -1;
    int mV1No = ++sV1Compte;
    static inline int sV1Compte = 0;
    virtual const char* getManagerName() const {
        return "PlaneModeCube";
    }
};

NameObj* createV1PlaneModeArea(const char* pName) {
    return new V1PlaneModeArea(pName);
}
