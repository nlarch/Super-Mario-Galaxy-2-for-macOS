#pragma once
#include <JSystem/JGeometry/TVec.hpp>
#include <cmath>
namespace NativeCompositionPlantArithmetic {
// Bounded host memory safety: no claim that the Wii rail accumulator was initialized.
inline bool finishCenter(TVec3f& sum,int actualHits){
 if(actualHits<=0)return false;
 sum.scale(1.0f/actualHits);
 return std::isfinite(sum.x)&&std::isfinite(sum.y)&&std::isfinite(sum.z);
}
inline f32 curve(f32 x,f32 x0,f32 y0,f32 m0,f32 x1,f32 y1,f32 m1){
    f32 a=(x-x0)/(x1-x0),a2=a*a,b=a2-a;
    return (y0+(((a+a)*b)-a2)*(y0-y1))-(x-x0)*(a*m0-((m0+m0*b)+m1*b));
}
inline f32 popCurve(f32 x){
    if(x>0.75f){if(x>0.92f)return curve(x,0.92f,1,0.55f,1,1,0);
        return curve(x,0.75f,3,-0.9f,0.92f,1,0.55f);}
    return curve(x,0,0,3,0.75f,3,-0.9f);
}
}
