// Ciel du vaisseau (WorldMapSyncSky), sous PETARI_V1. Retour de Nicolas sur c184 : fond bleu uni au lieu du ciel étoilé.
// Constaté dans le DOL G2 : WorldMapSyncSky est créé par la classe WorldMapSky (table 0x80649970), un Sky dont le modèle
// ne vient pas du nom placé : getModelName (0x80269370) prend GameDataFunction::getCurrentWorldId() comme indice d'une
// table de noms (0x806490A8 : WorldMap01Sky à WorldMap07Sky). Le port n'avait pas ce créateur : aucun ciel n'était dessiné.
// Simplifié et marqué : la V1 n'ouvre que le monde 1 et le port n'a pas getCurrentWorldId ; le modèle est WorldMap01Sky.
// Non porté : la branche de initModel (0x802693F0) qui ajoute une matrice de projection (comme ProjectionMapSky).
#include <cstdio>
#include "Game/Map/Sky.hpp"

class V1WorldMapSky : public Sky {
public:
    V1WorldMapSky(const char* pName) : Sky(pName) {}
    virtual void initModel(const char*) {
        Sky::initModel("WorldMap01Sky");
        std::fprintf(stderr, "[v1-ciel] WorldMapSyncSky cree, modele WorldMap01Sky (monde 1)\n");
    }
};

NameObj* createV1WorldMapSky(const char* pName) {
    return new V1WorldMapSky(pName);
}
