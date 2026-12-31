#pragma once
#include <atomic>
struct OSThread;
namespace NativeCompositionThreadPolicy {
enum class Phase { Inactive, Initializing, InitSealed, ExecutionBound, DestroyPending, Retiring, Retired };
struct State {
 Phase phase=Phase::Inactive;
 const void* origin=nullptr;
 const void* execution=nullptr;
 const void* retirement=nullptr;
 const void* destroyScheduler=nullptr;
 bool retryPending=false;
};
inline bool live(Phase p) { return p==Phase::Initializing||p==Phase::InitSealed||p==Phase::ExecutionBound; }
inline bool seal(State& s,const void* t) {
 if(!t||s.phase!=Phase::Initializing||s.origin!=t)return false;
 s.phase=Phase::InitSealed;return true;
}
inline bool adopt(State& s,const void* t) {
 if(!t||!s.origin||s.phase!=Phase::InitSealed||s.execution)return false;
 s.execution=t;s.phase=Phase::ExecutionBound;return true;
}
inline bool prepareRetry(State& s,const void* t) {
 if(!t||s.phase!=Phase::ExecutionBound||s.execution!=t||s.retryPending)return false;
 s.retryPending=true;return true;
}
inline bool commitRetry(State& s,const void* t) {
 if(!t||s.phase!=Phase::ExecutionBound||s.execution!=t||!s.retryPending)return false;
 s.retryPending=false;s.retirement=t;s.phase=Phase::Retiring;return true;
}
inline bool releaseDestroy(State& s,const void* t) {
 if(!t||s.retryPending)return false;
 if(s.phase==Phase::ExecutionBound&&s.execution!=t)return false;
 if((s.phase==Phase::Retiring||s.phase==Phase::Retired)&&s.retirement!=t)return false;
 if(s.phase!=Phase::InitSealed&&s.phase!=Phase::ExecutionBound&&s.phase!=Phase::Retiring&&s.phase!=Phase::Retired)return false;
 s.destroyScheduler=t;s.phase=Phase::DestroyPending;return true;
}
inline bool adoptDestroy(State& s,const void* t) {
 if(!t||!s.destroyScheduler||!s.origin||s.phase!=Phase::DestroyPending)return false;
 s.retirement=t;s.phase=Phase::Retiring;return true;
}
inline bool retirementCurrent(const State& s,const void* now,const void* captured) {
 return now&&captured&&captured==s.origin&&now==s.retirement&&
  (s.phase==Phase::Retiring||s.phase==Phase::Retired);
}
inline bool retired(State& s,const void* t) {
 if(s.phase==Phase::Retired)return t&&s.retirement==t;
 if(!t||s.phase!=Phase::Retiring||s.retirement!=t)return false;
 s.phase=Phase::Retired;return true;
}
// Existing Context keeps a single active owner, now published atomically at genuine phase handoffs.
// Value semantics permit the original Context={} reset without an extra registry or SDK layout.
class OwnerThread {
 std::atomic<const OSThread*> value{nullptr};
public:
 OwnerThread()=default;
 OwnerThread(const OwnerThread& o):value(static_cast<const OSThread*>(o)){}
 OwnerThread& operator=(const OwnerThread& o){return *this=static_cast<const OSThread*>(o);}
 OwnerThread& operator=(const OSThread* p){value.store(p,std::memory_order_release);return *this;}
 operator const OSThread*()const{return value.load(std::memory_order_acquire);}
};
inline bool claimAirCredit(unsigned& count,unsigned& mask,int tuple) {
 if(tuple<0||tuple>=2||count>=2||(mask&(1u<<tuple)))return false;
 ++count;mask|=1u<<tuple;return true;
}
}
