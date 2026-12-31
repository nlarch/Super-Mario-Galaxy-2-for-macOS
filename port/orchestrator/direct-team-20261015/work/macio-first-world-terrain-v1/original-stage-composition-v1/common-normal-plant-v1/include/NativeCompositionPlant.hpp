#pragma once
#include "Game/LiveActor/LiveActor.hpp"
#include "NativeCompositionPlantRewards.hpp"
namespace NativeCompositionPlant {
// Mutable source SBSS2 initial value, not a claimed immutable file constant.
extern f32 sourcePopNormalizeStart;
class PlantMember;
class PlantGroup : public LiveActor {
public:
 explicit PlantGroup(const char*);
 ~PlantGroup() override;
 void init(const JMapInfoIter&) override;
 void initAfterPlacement() override;
 void makeActorAppeared() override;
 void makeActorDead() override;
 void startClipped() override;
 void endClipped() override;
 void control() override;
 void attackSensor(HitSensor*,HitSensor*) override;
 bool receiveMsgPlayerAttack(u32,HitSensor*,HitSensor*) override;
 bool receiveOtherMsg(u32,HitSensor*,HitSensor*) override;
 void initMember(s32,const JMapInfoIter&);
 s32 placeOnCollisionFormCircle(TVec3f*,const TVec3f&,const TVec3f&,const TVec3f&);
 s32 placeOnRail(TVec3f*);
 f32 calcBoundingSphereRadius(const TVec3f&);
 void emitHintEffect();
 void controlDeadMemberEffect();
 PlantMember** mMembers;
 s32 mMemberCount,mItemCount,mPlantType,mShape,mItemType,mColor;
 s32 mUseGravity,mRandomYaw;
 f32 mHeight;
 s32 mDeadEffectTimer;
 TVec3f mHintPosition,mHintRotation;
 s32 mHintTimer,mHintIndex;
 NativeCompositionPlantRewards::Binding* mRewards;
};
class PlantMember : public LiveActor {
public:
 PlantMember(const char*,const char* model,bool useLight,bool strongLight);
 ~PlantMember() override;
 void init(const JMapInfoIter&) override;
 void appear() override;
 void makeActorAppeared() override;
 void control() override;
 bool tryEmitHint();
 void exeWait();void exeHint();void exeShakeWeak();void exeShakeMiddle();void exeShakeStrong();
 bool generateItem(PlantGroup*);
 void initPosture(bool randomYaw);
 bool tryShake(HitSensor*);
 bool tryPush(const TVec3f&,f32,bool);
 void animControl(PlantGroup*);
 s32 mPlantType;
 bool mHasItem,mCanEmit;
 f32 mScaleProgress;
};
}
