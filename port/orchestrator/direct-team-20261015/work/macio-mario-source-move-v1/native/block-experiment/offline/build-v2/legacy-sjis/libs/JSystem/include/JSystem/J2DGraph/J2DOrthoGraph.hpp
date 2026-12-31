#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/libs/JSystem/include/JSystem/J2DGraph/J2DOrthoGraph.hpp"
#pragma once

#include "JSystem/J2DGraph/J2DGrafContext.hpp"
#include "JSystem/JGeometry/TBox.hpp"

class J2DOrthoGraph : public J2DGrafContext {
public:
    J2DOrthoGraph();
    J2DOrthoGraph(f32, f32, f32, f32, f32, f32);

    virtual ~J2DOrthoGraph() {
    }
    virtual void setPort();
    virtual J2DGrafType getGrafType() const {
        return J2DGraf_Ortho;
    }
    virtual void setLookat();

    void setOrtho(const TBox2f& rBounds, f32 far, f32 near);

    void setOrtho(f32 x, f32 y, f32 width, f32 height, f32 far, f32 near) {
        setOrtho(TBox2f(x, y, x + width, y + height), far, near);
    }

    /* 0xBC */ TBox2f mOrtho;
    /* 0xCC */ f32 mNear;
    /* 0xD0 */ f32 mFar;
};

void J2DFillBox(f32 x, f32 y, f32 width, f32 height, JUtility::TColor color);
void J2DFillBox(const JGeometry::TBox2< f32 >& rBox, JUtility::TColor color);
