#pragma once
#include "NativeCompositionPipeScene.hpp"
class AreaObj;
class JMapInfo;
namespace NativeOriginalStageComposition {
enum class DepthOfFieldAreaStage : unsigned { Empty, Initializing, Ready };
struct DepthOfFieldAreaRecord {
    const AreaObj* actor=nullptr;
    const JMapInfo* info=nullptr;
    int row=-1;
    EarthenPipeSceneBinding scene{};
    DepthOfFieldAreaStage stage=DepthOfFieldAreaStage::Empty;
};
inline bool depthRecordEmpty(const DepthOfFieldAreaRecord& r) {
    return r.stage==DepthOfFieldAreaStage::Empty&&!r.actor&&!r.info&&r.row==-1&&
           !r.scene.initializer&&!r.scene.generation&&!r.scene.messages.owner&&!r.scene.messages.epoch;
}
inline bool depthRecordMatches(const DepthOfFieldAreaRecord& r,const AreaObj* actor,DepthOfFieldAreaStage stage) {
    return (stage==DepthOfFieldAreaStage::Initializing||stage==DepthOfFieldAreaStage::Ready)&&actor&&r.actor==actor&&
           r.stage==stage&&r.info&&r.row==1&&r.scene.initializer&&r.scene.generation&&
           r.scene.messages.owner&&r.scene.messages.epoch;
}
inline bool depthRecordCanBegin(const DepthOfFieldAreaRecord& current,const DepthOfFieldAreaRecord& staged) {
    return depthRecordEmpty(current)&&depthRecordMatches(staged,staged.actor,DepthOfFieldAreaStage::Initializing);
}
}
