#pragma once
namespace NativeKuriboInteraction::Detail {
// Source SDA order -4948..-4908; Unknown is not a Wii state.
enum class State { NonActive,AppearFromBox,ReservedAppear,BlowLand,Blow,Wander,Find,Chase,AttackSuccess,BindStarPointer,Stagger,Flat,Hip,Press,BlowDown,Dead,YoshiEaten,Unknown };
bool requestDead(State);bool stamp(State);bool punch(State);bool blow(State);bool dead(State);bool push(State);
}
