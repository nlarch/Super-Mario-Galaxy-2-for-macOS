#pragma once
#include "NativeSourceDepthOfFieldRenderer.hpp"
namespace NativeOriginalStageComposition {
inline bool sourceDofRendererEmpty(const SourceDofRendererRecord& r) {
    return r.stage==SourceDofRendererStage::Empty&&!r.area&&!r.blur&&!r.resource&&!r.depthCopy&&
        !r.gradients&&!r.gradientsArchive&&!r.gradientCount&&r.gradientIndex==-1;
}
inline bool sourceDofRendererPermitted(const SourceDofRendererRecord& r,const AreaObj* area) {
    return area&&r.area==area&&r.stage==SourceDofRendererStage::Permitted&&!r.blur&&!r.resource&&
        !r.depthCopy&&!r.gradients&&!r.gradientsArchive&&!r.gradientCount&&r.gradientIndex==-1;
}
inline bool sourceDofRendererConstructing(const SourceDofRendererRecord& r,const AreaObj* area,const DepthOfFieldBlur* blur) {
    return area&&blur&&r.area==area&&r.blur==blur&&r.stage==SourceDofRendererStage::Constructing;
}
inline bool sourceDofRendererComplete(const SourceDofRendererRecord& r,const AreaObj* area,SourceDofRendererStage stage) {
    return area&&r.area==area&&(stage==SourceDofRendererStage::Constructing||stage==SourceDofRendererStage::Ready)&&
        r.stage==stage&&r.blur&&r.resource&&r.depthCopy&&r.gradients&&r.gradientsArchive&&
        r.gradientCount==6&&r.gradientIndex==-1;
}
}
