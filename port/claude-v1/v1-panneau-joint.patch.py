# Vaisseau, trou devant le panneau de la carte (9 novembre 2026, bogue de Nicolas sur c192) : à charger juste après
# claude-vaisseau/vaisseau.patch.py. Ne modifie aucun fichier livré ; n'ajoute que des edits à PATCHES["WorldMapAccessPanel"].
# Preuve (archive WorldMapAccessPanel.arc) : InitCollision.bcsv = collision « WorldMapAccessPanel », capteur Body, joint « Panel » ;
# InitSensor.bcsv place Hit (rayon 170, z +120) et Hit2 (rayon 130, z -60) sur ce même joint. Le joint Panel est à z -267,3 et y +2
# de la racine du modèle. Le port posait la collision et les capteurs sur l'origine de l'objet : collision reculée de 267, d'où un trou
# de x -100 à 100 et de z 1150 à 1340 entre le pont (collision MarioFaceShipPlanet, qui s'arrête là) et le panneau. Mario y tombait
# et restait coincé sous la coque (partie c192 : -480,2120,-204 puis 32,1301,1451, sol=0).
_P = PATCHES["WorldMapAccessPanel"]
_P["edits"] += [
    (b'#include "Game/Util/MathUtil.hpp"\n',
     b'#include "Game/Util/MathUtil.hpp"\n#include "Game/Util/JointUtil.hpp"\n'),
    (b'MR::addHitSensorMapObj(this, "Hit", 8, cHitRadius, TVec3f(0.0f, 0.0f, 120.0f));',
     b'MR::addHitSensorAtJointMapObj(this, "Hit", "Panel", 8, cHitRadius, TVec3f(0.0f, 0.0f, 120.0f));'),
    (b'MR::addHitSensorMapObj(this, "Hit2", 8, cHit2Radius, TVec3f(0.0f, 0.0f, -60.0f));',
     b'MR::addHitSensorAtJointMapObj(this, "Hit2", "Panel", 8, cHit2Radius, TVec3f(0.0f, 0.0f, -60.0f));'),
    (b'MR::initCollisionParts(this, "WorldMapAccessPanel", getSensor("body"), nullptr);',
     b'MR::initCollisionParts(this, "WorldMapAccessPanel", getSensor("body"), MR::getJointMtx(this, "Panel"));\n'
     b'    std::fprintf(stderr, "[v1-panneau] collision et capteurs sur le joint Panel\\n");'),
    # Pose de test : sur le joint Panel (le dessus du panneau), plus sur l'origine de l'objet, qui est maintenant sous le socle de la barre.
    (b'TVec3f pos(mPosition.x, mPosition.y + 60.0f, mPosition.z);',
     b'MtxPtr jm = MR::getJointMtx(this, "Panel");\n'
     b'            TVec3f pos(jm[0][3], jm[1][3] + 60.0f, jm[2][3]);'),
]
