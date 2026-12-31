#pragma once
class LiveActor; class HitSensor;
namespace NativeOriginalTakobo {
struct InkBinding;
// Source normal-player branch only. All other receiver profiles refuse before dispatch.
void requireInkPlayerContact(const InkBinding&,const LiveActor&,const HitSensor* sender,const HitSensor* receiver);
}
