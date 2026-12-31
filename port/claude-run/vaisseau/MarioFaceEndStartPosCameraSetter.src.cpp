// Fin de la caméra de départ au vaisseau (MarioFaceEndStartPosCameraSetter), 8 novembre 2026.
// DOL : créateur 0x80342C50, init 0x801367E0. L'objet inscrit MR::endStartPosCamera (0x8001E3C0, via 0x80136920) comme action
// des six démos de départ du vaisseau (registerDemoActionFunction 0x80137D50) : départ depuis l'écran de fichiers, après les deux
// fins, depuis la carte du monde, juste après la première étoile, après le game over. Pendant la démo d'arrivée, la caméra de
// départ (s:0001, XZ_PARA) prend donc fin et la caméra normale reprend.
// Le port ne joue pas ces démos (DemoGroup non créés) : sans cet objet, s:0001 restait active toute la visite (trace
// [cam-chunk] sur c187t, un seul réglage en 73 s). Ici, l'action est faite une fois, à la première image de l'objet, et le réglage
// déjà appliqué est oublié (drapeau gV1FinDepartSansReglage, voir camera-depart.patch.py).
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"

extern bool gV1FinDepartSansReglage;

class V1EndStartPosCameraSetter : public LiveActor {
public:
    V1EndStartPosCameraSetter(const char* pName) : LiveActor(pName), mDone(false) {}
    virtual void init(const JMapInfoIter& rIter) {
        MR::initDefaultPos(this, rIter);
        MR::connectToSceneMapObjMovement(this);
        MR::invalidateClipping(this);
        makeActorAppeared();
        std::fprintf(stderr, "[v1-camera-depart] setter cree en %.0f,%.0f,%.0f\n", mPosition.x, mPosition.y, mPosition.z);
    }
    // Deuxième image : après le déplacement de Mario par la transformation du pont (MarioFacePlanetPrevious, première image).
    // Dans le jeu, la fin de la démo d'arrivée remet aussi la caméra à zéro ; ici resetCameraMan, sinon le panoramique vertical
    // (vpanuse des réglages XZ_PARA) garde la hauteur de Mario d'avant le déplacement et la caméra reste dans la coque (ar4-c188t4).
    virtual void control() {
        if (!mDone && ++mImages >= 2) {
            mDone = true;
            gV1FinDepartSansReglage = true;
            MR::endStartPosCamera();
            MR::resetCameraMan();
            std::fprintf(stderr, "[v1-camera-depart] fin de la camera de depart (MR::endStartPosCamera) et remise a zero de la camera\n");
        }
    }
    bool mDone;
    int mImages = 0;
};

NameObj* createV1EndStartPosCameraSetter(const char* pName) {
    return new V1EndStartPosCameraSetter(pName);
}
