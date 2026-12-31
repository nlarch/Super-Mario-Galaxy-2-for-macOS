#pragma once
#include "NativeCompositionPipeScene.hpp"
class AreaObj;
class JMapInfo;
namespace NativeOriginalStageComposition {
enum class DeathAreaStage : unsigned { Empty, Initializing, Ready };
struct DeathAreaRecord {
    const AreaObj* actor=nullptr;
    const JMapInfo* info=nullptr;
    int row=-1;
    EarthenPipeSceneBinding scene{};
    DeathAreaStage stage=DeathAreaStage::Empty;
};
inline bool deathRecordEmpty(const DeathAreaRecord& r) {
    return r.stage==DeathAreaStage::Empty&&!r.actor&&!r.info&&r.row==-1&&
           !r.scene.initializer&&!r.scene.generation&&!r.scene.messages.owner&&!r.scene.messages.epoch;
}
inline bool deathRecordMatches(const DeathAreaRecord& r,const AreaObj* actor,DeathAreaStage stage) {
    return (stage==DeathAreaStage::Initializing||stage==DeathAreaStage::Ready)&&actor&&r.actor==actor&&
           r.stage==stage&&r.info&&r.row==0&&r.scene.initializer&&r.scene.generation&&
           r.scene.messages.owner&&r.scene.messages.epoch;
}
inline bool deathRecordCanBegin(const DeathAreaRecord& current,const DeathAreaRecord& staged) {
    return deathRecordEmpty(current)&&deathRecordMatches(staged,staged.actor,DeathAreaStage::Initializing);
}
}
