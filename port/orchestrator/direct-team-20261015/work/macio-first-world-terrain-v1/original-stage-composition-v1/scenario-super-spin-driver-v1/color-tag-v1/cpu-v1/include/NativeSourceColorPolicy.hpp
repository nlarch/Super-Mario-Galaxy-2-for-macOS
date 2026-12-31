#pragma once
#include <cstdint>
namespace NativeSourceColorPolicy {
struct Color {std::uint8_t r,g,b,a;};
static constexpr Color palette[15]={
 {255,255,255,255},
 {220,130,130,255},
 {80,170,80,255},
 {80,140,210,255},
 {235,200,0,255},
 {180,110,200,255},
 {255,160,100,255},
 {190,190,200,255},
 {220,130,130,255},
 {80,170,80,255},
 {80,140,210,255},
 {235,200,0,255},
 {180,110,200,255},
 {255,160,100,255},
 {190,190,200,255},
};
inline bool supported(unsigned group,unsigned tag,unsigned bytes,std::uint16_t value) {
 return group==0 && tag==3 && bytes==2 && (value==1 || value==0xffffu);
}
inline unsigned index(std::uint16_t value,bool info) {
 unsigned result=value==0xffffu?0u:unsigned(value);
 if(info && result>0 && result<8) result+=7;
 return result;
}
inline bool preSpacing(bool noCharSpace,unsigned flags) {return !noCharSpace && !(flags&1u);}
inline bool mutatesColor(bool shadow,bool measuring) {return !shadow && !measuring;}
inline Color withAlpha(Color rgb,std::uint8_t alpha) {rgb.a=alpha;return rgb;}
}
