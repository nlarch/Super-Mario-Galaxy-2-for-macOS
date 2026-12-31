#pragma once
namespace NativeCompositionSupportFlushRewards { namespace Detail {
constexpr unsigned HostCount=10,SceneProducerCount=24;
// Source constructor/CSV declaration plus explicit init declaration; not an award quota.
constexpr int DeclaredPerHost=6;
constexpr bool canReserve(unsigned total,unsigned support,bool idle,bool seen) {
 return total<SceneProducerCount&&support<HostCount&&idle&&!seen;
}
constexpr bool declaration(int declared,int appeared,int collected) {
 return declared==DeclaredPerHost&&appeared==0&&collected==0;
}
}}
