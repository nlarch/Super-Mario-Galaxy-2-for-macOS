#pragma once
namespace NativeSourceDreamerMissPolicy {
inline bool validCount(int n) { return n >= 1 && n <= 255; }
inline bool validScenario(unsigned count, int scenario) {
    return count >= 1 && count <= 255 && scenario >= 1 && static_cast<unsigned>(scenario) <= count;
}
inline unsigned char increment(unsigned char value) {
    const unsigned clamped=value > 99 ? 99 : value;
    const unsigned next=clamped+1;
    return static_cast<unsigned char>(next > 99 ? 99 : next);
}
inline bool exportable(const unsigned char* values, unsigned count) {
    if (!values || count==0 || count>255) return false;
    for (unsigned i=0;i<count;++i) if(values[i]!=0) return false;
    return true;
}
inline void reset(unsigned char* values, unsigned count) {
    for (unsigned i=0;i<count;++i) values[i]=0;
}
}
