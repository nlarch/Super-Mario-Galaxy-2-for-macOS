// Zones de caméra hors composition du niveau (prologue d'abord), sous PETARI_V1.
// Dans le port, CameraArea n'est créée que par la composition native du niveau 1 (créateur qui s'arrête ailleurs) ;
// le prologue n'avait donc aucune zone de caméra et sa caméra restait fixe. Ici, chaque CameraArea placée devient une
// zone de caméra cube de G1 (gestionnaire « CubeCamera »), qui choisit la caméra de sa zone par son argument 0, comme
// dans le jeu. Le format des paramètres de caméra G2 lus par le port reste à vérifier en jeu (première sonde).
#include <cstdio>
#include "Game/AreaObj/CubeCamera.hpp"

class V1CameraArea : public CubeCameraArea {
public:
    V1CameraArea(const char* pName) : CubeCameraArea(-1, pName) {}
    virtual void init(const JMapInfoIter& rIter) {
        CubeCameraArea::init(rIter);
        std::fprintf(stderr, "[v1-camera] zone CameraArea creee, camera %d, zone %d, gestionnaire %s\n",
                     int(mObjArg0), int(getZoneID()), getManagerName());
    }
    // AreaObj::init inscrit la zone auprès du gestionnaire nommé par getManagerName() (mName par défaut, ici « CameraArea »,
    // qui n'existe pas : plantage dans AreaObjMgr::entry, sonde 17 de port-messages). Même choix que la composition du niveau.
    virtual const char* getManagerName() const {
        return "CubeCamera";
    }
};

NameObj* createV1CameraArea(const char* pName) {
    return new V1CameraArea(pName);
}
