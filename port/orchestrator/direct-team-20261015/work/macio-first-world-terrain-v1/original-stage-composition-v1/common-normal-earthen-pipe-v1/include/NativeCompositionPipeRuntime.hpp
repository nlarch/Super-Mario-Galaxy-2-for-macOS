#pragma once
#include <cstdint>
class EarthenPipe; class JMapInfoIter; class HitSensor; class MarioActor; class CollectTico;
namespace NativeCompositionPipe {
void begin(EarthenPipe&,const JMapInfoIter&);
void finish(EarthenPipe&);
void prepareInitProfile(EarthenPipe&,const JMapInfoIter&);
void requireActor(const EarthenPipe*);
void requireBeforeBind(EarthenPipe&,HitSensor*,HitSensor*);
void requireBound(EarthenPipe&);
void noteInFirstStep(EarthenPipe&);
void noteOutFirstStep(EarthenPipe&);
void cancelBound(EarthenPipe&);
void pauseFollowBeforeOut(EarthenPipe&);
void prepareRelease(EarthenPipe&);
void logReleaseGeometry(EarthenPipe&,float,float,float);
void requireNullBgmDecision(EarthenPipe&,const char*);
void startWarpSound(EarthenPipe&);
void startReleaseSounds(EarthenPipe&);
void armSilhouetteTimer(EarthenPipe&,std::uint32_t);
void tickSilhouetteTimer(const MarioActor*);
bool suppressSilhouette(const MarioActor*);
void rejectCollectTicoConstruction(const CollectTico*);
}
