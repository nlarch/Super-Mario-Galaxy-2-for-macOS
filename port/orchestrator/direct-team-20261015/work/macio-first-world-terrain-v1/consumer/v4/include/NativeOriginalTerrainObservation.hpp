#pragma once
#include <cstdint>
// Read-only native game-thread publication. No SDK pointers escape to the app.
namespace NativeFirstWorld {
enum class FloorKind : std::uint8_t { None=0, Main=1, MoveLimit=2, Other=3 };
struct Observation {
    std::uint64_t generation=0;
    std::uint64_t controlCalls=0;
    bool stable=false;
    bool profileOriginal=false;
    bool selectionValid=false;
    bool mainPartsRegistered=false;
    bool grounded=false;
    bool contactMain=false;
    bool contactOther=false; // Any other actual ground parts, including MoveLimit, never main.
    bool gravityAtStartValid=false;
    bool gravityCurrentValid=false;
    float startPosition[3]={};
    float normalGravityAtStart[3]={};
    float normalGravityCurrent[3]={};
    std::int32_t priorityAtStart=-1;
    std::int32_t priorityCurrent=-1;
    // Mario logical grounding and selected world-space Triangle, after movement.
    // The older grounded/contact fields above remain Binder-only diagnostics.
    bool marioGrounded=false;
    bool marioFloorValid=false;
    FloorKind marioFloorKind=FloorKind::None;
    std::int32_t marioFloorPrism=-1;
    std::int32_t marioFloorZone=-1; // CollisionParts::getPlacementZoneID(), not owner inference.
    std::int32_t marioFloorKeeper=-1; // Native collision category; MAIN is category 0.
    float marioFloorNormal[3]={};
    float marioFloorVertex[3]={}; // Triangle::getPos(0), transformed by actual Parts matrix.
    float marioGroundPosition[3]={}; // Native Mario::mGroundPos (selected ray intersection).
    float marioFloorDistance=0.0f; // dot(Mario::mPosition - vertex0, faceNormal), signed world units.
};
Observation observeOriginalTerrain();
}
