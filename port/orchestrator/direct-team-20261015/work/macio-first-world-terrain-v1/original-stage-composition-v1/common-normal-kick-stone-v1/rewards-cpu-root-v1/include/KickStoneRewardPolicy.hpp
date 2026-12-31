#pragma once
namespace NativeCompositionKickStoneRewards { namespace Detail {
// New role cap1; old producer caps and old award cap24 are preserved separately.
constexpr bool canReserve(unsigned total,unsigned legacy,unsigned kick) {
 return total<31&&legacy<=24&&kick==0;
}
constexpr bool awardBounds(unsigned legacyStars,unsigned kickStars) {
 return legacyStars<=24&&kickStars<=1;
}
constexpr bool declaration(bool coin,bool star,int maximum,int living,int got,unsigned launched,unsigned awards) {
 return !coin&&star&&maximum==1&&living>=0&&got>=0&&living<=1&&got<=1&&living+got<=1&&launched<=1&&awards<=launched;
}
struct Emission {
 bool consumed=false;
 bool dispatched=false;
 bool reserve(bool eligible,bool busy) {
  if(consumed||!eligible||busy)return false;
  consumed=true;
  return true;
 }
};
}}
