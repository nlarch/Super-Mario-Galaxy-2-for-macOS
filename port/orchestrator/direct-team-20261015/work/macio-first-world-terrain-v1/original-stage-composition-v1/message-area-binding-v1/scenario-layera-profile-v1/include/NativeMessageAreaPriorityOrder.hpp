#pragma once
namespace NativeScenarioMessageAreaDetail {
// Entries and Priority keys were fenced together before append. Source swaps only previous>current.
template<class T> inline void stableInsertLast(T* entries,int* priorities,unsigned count){
 if(!count)return;
 unsigned i=count-1;
 while(i>0&&priorities[i-1]>priorities[i]){
  T saved=entries[i-1];entries[i-1]=entries[i];entries[i]=saved;
  int priority=priorities[i-1];priorities[i-1]=priorities[i];priorities[i]=priority;
  --i;
 }
}
}
