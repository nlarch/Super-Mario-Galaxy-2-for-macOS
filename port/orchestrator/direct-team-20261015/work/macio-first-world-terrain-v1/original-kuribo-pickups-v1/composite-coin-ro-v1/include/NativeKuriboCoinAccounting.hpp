#pragma once
#include <cstdint>
namespace NativeKuriboPickups {
enum class CoinReadStatus { Ready=0, WrongProfile, WrongEpoch, NotPrepared, WrongOwner, Inconsistent };
struct CoinAccounting {
    std::uint64_t generation=0,controlCalls=0;
    std::int32_t stageCount=0,hudCount=0;
    std::uint32_t generatedRequests=0,generatedAccepted=0,generatedAwards=0;
    std::uint32_t hostDeclared=0,hostAppeared=0,hostCollected=0;
    bool generatedCoinPresent=false,generatedCoinDead=false,producerDead=false;
};
// Read ONLY on the scene/game owner thread after the actual list, never from arbitrary app threads.
// Epoch/owner checks precede SDK reads; Ready publishes a complete value, failure leaves out unchanged.
// Producer death in the same still-owned generation is legitimate; teardown never is.
CoinReadStatus readCoinAccounting(unsigned long long expectedGeneration,CoinAccounting& out);
namespace Detail {
// Current closed profile: one placed award and one source-generated award, no auxiliary count.
inline bool validCoinAccounting(const CoinAccounting& s) {
    return s.generation!=0 && s.controlCalls!=0 && s.generatedRequests<=1
        && s.generatedRequests==s.generatedAccepted && s.generatedAccepted==s.generatedAwards
        && s.hostDeclared==1 && s.hostAppeared<=1 && s.hostCollected==s.generatedAwards
        && s.hostCollected<=s.hostAppeared && s.generatedCoinPresent==(s.hostAppeared==1)
        && (!s.generatedCoinDead||s.generatedCoinPresent)
        && (!s.generatedAwards||(s.generatedCoinPresent&&s.generatedCoinDead))
        && s.stageCount>=0 && s.stageCount<=2 && s.hudCount==s.stageCount
        && s.stageCount>=static_cast<std::int32_t>(s.generatedAwards)
        && s.stageCount<=static_cast<std::int32_t>(s.generatedAwards+1);
}
}
}
