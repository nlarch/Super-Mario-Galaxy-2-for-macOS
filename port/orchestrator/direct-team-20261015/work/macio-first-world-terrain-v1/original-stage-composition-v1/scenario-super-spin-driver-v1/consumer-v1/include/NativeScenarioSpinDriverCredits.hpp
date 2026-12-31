#pragma once
namespace NativeOriginalStageComposition {
inline bool claimScenarioSpinDriverCredit(unsigned& count,unsigned& mask,int ordinal) {
 if(ordinal<0||ordinal>=4||count>=4)return false;
 const unsigned bit=1u<<static_cast<unsigned>(ordinal);
 if(mask&bit)return false;
 ++count;mask|=bit;return true;
}
}
