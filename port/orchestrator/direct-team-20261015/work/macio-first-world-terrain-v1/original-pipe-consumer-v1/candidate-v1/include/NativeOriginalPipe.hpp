#pragma once
#include <cstdint>
class StageDataHolder;
class EarthenPipe;
class HitSensor;
class CollectTico;
class MarioActor;
namespace NativeOriginalPipe {
struct Pair;
bool requested();
Pair* createSelectedPair(StageDataHolder&, std::uint64_t generation);
void placeSelectedPair(Pair&);
bool isSelected(const EarthenPipe*);
void requireBeforeBind(EarthenPipe&, HitSensor* sender, HitSensor* receiver);
void requireBound(EarthenPipe&);
void cancelBound(EarthenPipe&);
void pauseFollowBeforeOut(EarthenPipe&);
void prepareRelease(EarthenPipe&);
void requireNullBgmDecision(EarthenPipe&, const char* phase);
void rejectCollectTicoConstruction(const CollectTico*);
void prepareSounds(Pair&);
void startWarpSound(EarthenPipe&);
void startReleaseSounds(EarthenPipe&);
void attachMario(Pair&, const MarioActor&, std::uint64_t generation);
void tickSilhouetteTimer(const MarioActor*);
bool suppressSilhouette(const MarioActor*);
void armSilhouetteTimer(EarthenPipe&, std::uint32_t count);
void invalidate(Pair&);
void reportAfterMovement(const Pair&, std::uint64_t generation, std::uint64_t calls);
void reportAfterCalc(const Pair&, std::uint64_t generation, std::uint64_t calls);
}

class CollectTicoHolder; // Opaque optional G2 owner, no substitute implementation.
namespace NativeMarioFixture {
NativeOriginalPipe::Pair& requirePipePair();
const CollectTicoHolder* requireAbsentCollectTicoOwner(std::uint64_t generation);
}
namespace NativeCoinConsumer {
void preparePipeActionSounds(std::uint64_t generation);
void requirePipeActionSounds(std::uint64_t generation);
void startPipeWarpSound(std::uint64_t generation);
void startPipePlayerSounds(std::uint64_t generation);
void pauseFollowPass(std::uint64_t generation);
void resumeAndClearFollowPass(std::uint64_t generation);
}
