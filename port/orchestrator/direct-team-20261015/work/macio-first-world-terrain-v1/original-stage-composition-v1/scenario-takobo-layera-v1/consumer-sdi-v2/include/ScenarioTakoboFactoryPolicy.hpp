#pragma once
// Private production POD policy only; no actor/SDK/owner mock or public capability.
namespace SourceScenarioTakoboPolicy {
enum class State {Empty,Reserved,FactoryCreated,Initializing,Ready,Retired};
enum class Retirement {None,CancelReserved,CancelPrebind,FactoryTombstone,BoundTombstone,Idempotent,Refuse};
inline bool live(State s){return s==State::Reserved||s==State::FactoryCreated||s==State::Initializing||s==State::Ready;}
inline bool canPublish(State s,bool actor,bool profile,bool producer,bool busy,bool alreadyPublished){
 return s==State::Reserved&&!actor&&!profile&&!producer&&!busy&&!alreadyPublished;
}
inline bool canBegin(State s,bool sameActor,bool sameCreator,bool published,bool profile,bool producer,bool busy){
 return s==State::FactoryCreated&&sameActor&&sameCreator&&published&&!profile&&!producer&&!busy;
}
inline Retirement retirement(State s,bool actor,bool profile,bool producer,bool busy,bool published){
 if(busy)return Retirement::Refuse;
 switch(s){
 case State::Empty:return (!actor&&!profile&&!producer&&!published)?Retirement::None:Retirement::Refuse;
 case State::Reserved:return (!actor&&!profile&&!producer&&!published)?Retirement::CancelReserved:Retirement::Refuse;
 case State::FactoryCreated:return (actor&&!profile&&!producer&&published)?Retirement::FactoryTombstone:Retirement::Refuse;
 case State::Initializing:
  if(actor&&!profile&&!producer)return published?Retirement::FactoryTombstone:Retirement::CancelPrebind;
  return actor&&profile&&published?Retirement::BoundTombstone:Retirement::Refuse;
 case State::Ready:return actor&&profile&&producer&&published?Retirement::BoundTombstone:Retirement::Refuse;
 case State::Retired:return actor&&published?Retirement::Idempotent:Retirement::Refuse;
 }
 return Retirement::Refuse;
}
}
