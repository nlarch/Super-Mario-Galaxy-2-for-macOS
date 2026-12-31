#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
// Actual scene/placement lease and owned JMap/resource buffer before row fields.
// False only outside current composition or for authenticated foreign-name rows.
// Unknown/stale iter within the actual composition refuses before legacy effects.
bool sourceAsteroidBPlacement(const JMapInfoIter&);
}
