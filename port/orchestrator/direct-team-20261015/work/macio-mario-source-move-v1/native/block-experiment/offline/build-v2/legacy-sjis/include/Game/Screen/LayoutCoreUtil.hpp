#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/LayoutCoreUtil.hpp"
#pragma once

#include <JSystem/JGeometry/TVec.hpp>
#include <nw4r/lyt/pane.h>
#include <nw4r/lyt/textBox.h>

namespace LayoutCoreUtil {
    const char* getPaneUserData(const nw4r::lyt::Pane*, char*);
    u16 setTextBoxMessage(nw4r::lyt::TextBox* pTextBox, const PetariChar16* pMsg);
    void initTextBoxPane(nw4r::lyt::TextBox* pTextBox, const char* pStr, u32 allocSize);
    void reallocateTextBoxMessage(nw4r::lyt::TextBox* pTextBox, u32 allocSize);
};  // namespace LayoutCoreUtil

namespace MR {
    void convertScreenPosToLayoutPos(TVec2f*, const TVec2f&);
    void convertLayoutPosToScreenPos(TVec2f*, const TVec2f&);
    void convertPaneLocalPosToScreenPos(TVec2f*, const nw4r::lyt::Pane*, const TVec2f&);
};  // namespace MR
