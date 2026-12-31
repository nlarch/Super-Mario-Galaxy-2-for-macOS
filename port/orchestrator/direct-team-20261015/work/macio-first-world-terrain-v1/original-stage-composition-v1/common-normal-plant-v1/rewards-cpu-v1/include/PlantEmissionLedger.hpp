#pragma once
namespace NativeCompositionPlantRewards { namespace Detail {
enum class Reserve { Accepted, WrongPhase, ForeignMember, NoSourceItem, AlreadyConsumed, Surplus };
template<class Actor> struct BirthTicket { Actor* actor=nullptr;bool claimed=false; };
template<class Actor> BirthTicket<Actor>* latestBirth(BirthTicket<Actor>* first,unsigned count,Actor* actor){
 if(!actor||count>3)return nullptr;
 for(unsigned i=count;i>0;--i)if(first[i-1].actor==actor)return first+i-1;
 return nullptr;
}
struct EmissionLedger {
 unsigned count=0,quota=0,used=0;bool consumed[12]{};
 Reserve reserve(unsigned index,bool phase,bool live,bool hasItem,bool canEmit,bool concurrent){
  if(!phase||concurrent)return Reserve::WrongPhase;
  if(index>=count||count>12)return Reserve::ForeignMember;
  if(consumed[index])return Reserve::AlreadyConsumed;
  if(!live||!hasItem||!canEmit)return Reserve::NoSourceItem;
  if(quota>3||used>=quota)return Reserve::Surplus;
  consumed[index]=true;++used;return Reserve::Accepted;
 }
};
}}
