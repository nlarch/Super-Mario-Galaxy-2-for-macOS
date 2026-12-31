#pragma once
namespace NativeKuriboPickups {
class Context;
void destroyContext(Context*);
// These fields belong to the genuine SceneResult, never the app or the actor.
struct StageState {
    int starCount=0;
    int oneUpThreshold=0;
    Context* context=nullptr;
};
namespace Detail {
struct Delta { int count; int threshold; bool oneUp; };
// Source addStarPieceNum: exactly one threshold advance per invocation.
Delta applyStarDelta(int oldCount,int oldThreshold,int delta);
}
}
