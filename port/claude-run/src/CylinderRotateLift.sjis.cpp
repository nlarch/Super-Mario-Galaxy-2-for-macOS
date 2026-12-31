// CylinderRotateLift n'a pas de classe : ProductMapObjDataTable.bcsv le rattache a RotateMoveObj.
#include "Game/MapObj/RotateMoveObj.hpp"
#include <cstdio>

NameObj* createDiagCylinderRotateLift(const char* pName) {
    std::fprintf(stderr, "[diag-obj] CylinderRotateLift cree\n");
    return new RotateMoveObj(pName);
}
