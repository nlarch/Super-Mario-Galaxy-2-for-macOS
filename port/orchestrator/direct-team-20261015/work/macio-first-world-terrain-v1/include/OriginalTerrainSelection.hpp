#pragma once
#include "Game/Util/JMapInfo.hpp"
class StageDataHolder;

// Private query ABI. Implementation belongs exclusively to the world consumer.
// Every iterator borrows original, already attached StageDataHolder storage.
namespace NativeFirstWorld {
struct PlacementView {
    const StageDataHolder* owner = nullptr;
    JMapInfoIter row;
};
enum class QueryResult {
    Ok, End, WrongProfile, Missing, Ambiguous, InvalidOwner, InvalidFields
};
// Scope: IslandFleetGalaxy scenario1, root zone0 Start MarioNo0.
QueryResult queryStart(const StageDataHolder& root, PlacementView& out);
// Return root's active HoleSphere3Zone placement and that child's original
// UFOShapePassThroughPlanet row, rather than a proximity-selected model.
QueryResult queryTerrain(const StageDataHolder& root, PlacementView& zonePlacement,
                         PlacementView& terrain);
// Enumerate original active gravity rows from this exact owner (root or selected
// child). End is a genuine enumeration boundary, not an unported-gravity fallback.
QueryResult queryGravity(const StageDataHolder& owner, unsigned ordinal, PlacementView& out);
}
