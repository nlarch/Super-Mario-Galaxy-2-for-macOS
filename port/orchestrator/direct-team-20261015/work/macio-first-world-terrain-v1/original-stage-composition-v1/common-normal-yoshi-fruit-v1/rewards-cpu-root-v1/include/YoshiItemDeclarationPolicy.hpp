#pragma once
namespace NativeCompositionYoshiItemRewards { namespace Detail {
enum class Role { PlacedRoot, AttachedFruit };
constexpr unsigned SceneCapacity=30,LegacyCapacity=24,PerRole=3;
constexpr bool canReserve(unsigned total,unsigned legacy,unsigned roleCount,unsigned tuple,bool seen,bool idle,bool parentCurrent) {
 return total<SceneCapacity&&legacy<=LegacyCapacity&&roleCount<PerRole&&tuple<PerRole&&!seen&&idle&&parentCurrent;
}
constexpr bool declaration(Role role,bool hasCoin,int coinMax,int coinAppeared,int coinCollected,bool hasStar,int starMax,int starAppeared,int starCollected) {
 return role==Role::PlacedRoot
  ?hasCoin&&coinMax==1&&coinAppeared==0&&coinCollected==0&&!hasStar
  :role==Role::AttachedFruit&&!hasCoin&&hasStar&&starMax==1&&starAppeared==0&&starCollected==0;
}
}}
