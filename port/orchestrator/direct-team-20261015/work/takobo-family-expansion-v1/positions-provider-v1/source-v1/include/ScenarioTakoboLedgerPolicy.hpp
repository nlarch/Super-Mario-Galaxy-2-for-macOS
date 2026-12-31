#pragma once
#include <cstddef>
#include <cstdint>
namespace NativeScenarioTakoboLedger { namespace Policy {
// Existing scoped retained producers, not limits on the new source family/game.
constexpr unsigned RetainedLegacy=24,RetainedNonPlant=5,RetainedPlant=9,RetainedSupport=10;
constexpr unsigned YoshiPerRole=3,Kick=1;
constexpr bool extent(std::size_t actual,unsigned total,unsigned scenario){
 return scenario<=total&&total-scenario<=31&&std::size_t(total)<actual;
}
constexpr bool scenarioReservation(unsigned retainedLegacy,unsigned retainedNonPlant,unsigned retainedPlant,unsigned retainedSupport){
 return retainedLegacy<=RetainedLegacy&&retainedNonPlant<=RetainedNonPlant&&retainedPlant<=RetainedPlant&&retainedSupport<=RetainedSupport;
}
constexpr bool awards(unsigned retainedCoins,unsigned scenarioCoins,unsigned retainedStars,unsigned scenarioStars,unsigned kickStars,unsigned actualScenarioRecords){
 return retainedCoins<=44&&std::uint64_t(scenarioCoins)<=std::uint64_t(actualScenarioRecords)&&retainedStars<=24&&std::uint64_t(scenarioStars)<=3ull*actualScenarioRecords&&kickStars<=1;
}
constexpr bool hostCounters(int coinMax,int coinLive,int coinGot,int starMax,int starLive,int starGot,unsigned launched,unsigned starAwards,unsigned coinRequests,unsigned coinAccepted,unsigned coinAwards){
 return coinMax==1&&coinLive>=0&&coinGot>=0&&coinLive<=1&&coinGot<=coinLive&&starMax==3&&starLive>=0&&starGot>=0&&starLive+starGot<=3&&launched<=3&&starAwards<=launched&&coinRequests<=1&&coinAccepted<=coinRequests&&coinAwards<=coinRequests;
}
}}
