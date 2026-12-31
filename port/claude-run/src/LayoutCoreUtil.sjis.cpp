#include <cstdio>
#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/pointer-picture-v17/LayoutCoreUtil.cpp"
#include "NativePictureReplace.hpp"
#include "MessageTextBridge.hpp"
#include "Game/Util/EventUtil.hpp"
#include "native_stationed_profile.hpp"
#include <revolution/os.h>
#include "Game/Screen/LayoutCoreUtil.hpp"
#include "Game/Screen/CustomTagProcessor.hpp"
#include "Game/Screen/ReplaceTagProcessor.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/MessageUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include <cstring>
#include <revolution/mtx.h>
const std::uint16_t* v1NomJoueur(unsigned index, bool luigi, std::size_t& longueur) {
    char label[40];std::snprintf(label,sizeof label,"System_PlayerName%u%02u",luigi?1u:0u,index);
    const PetariChar16* m=MR::getGameMessageDirect(label);
    if(!m)m=MR::getSystemMessageDirect(label);
    longueur=0;
    if(!m){std::fprintf(stderr,"[v1-info] nom du joueur %s introuvable\n",label);return nullptr;}
    const std::uint16_t* u=reinterpret_cast<const std::uint16_t*>(m);
    std::size_t borne=32;galaxy2::message::Text t{};
    if(PetariNative::resolveMessageText(u,t)&&t.unitCount<borne)borne=t.unitCount;
    while(longueur<borne&&u[longueur]!=0&&u[longueur]!=0x0e)++longueur;
    std::fprintf(stderr,"[v1-info] nom du joueur %s : %u unites\n",label,unsigned(longueur));
    return u;
}

namespace LayoutCoreUtil {

    const char* getPaneUserData(const nw4r::lyt::Pane* pPane, char* pUserData) {
        MR::copyMemory(pUserData, pPane->mUserData, 8);
        pUserData[8] = '\0';
        return pUserData;
    }

    u16 setTextBoxMessage(nw4r::lyt::TextBox* pTextBox, const PetariChar16* pMsg) {
        PetariChar16 buffer[512];
        if(!pMsg&&std::getenv("PETARI_DIAG_PLACEMENT")){buffer[0]=0;return pTextBox->SetString(buffer,0,0);}
        if (NativeStationedG2::active()) {
            galaxy2::message::Text source{};
            if (PetariNative::resolveMessageText(reinterpret_cast<const std::uint16_t*>(pMsg),source)) {
                auto result=ReplaceTagProcessor::ReplaceMsbtBounded(reinterpret_cast<std::uint16_t*>(buffer),512,source,
                    [](void*) { return MR::isPlayerLuigi(); },nullptr);
                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok)std::fprintf(stderr,"[v1-info] texte refuse par Replace, statut %u, boite %s\n",unsigned(result.status),pTextBox->mName);
                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok&&std::getenv("PETARI_DIAG_PLACEMENT")){buffer[0]=0;return pTextBox->SetString(buffer,0,0);}
                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok)
                    OSPanic(__FILE__,__LINE__,"MSBT Picture Replace refused: status=%u",unsigned(result.status));
                return pTextBox->SetString(buffer,0,static_cast<u16>(result.written));
            }
        }
        ReplaceTagProcessor::Replace(buffer, pMsg);
        return pTextBox->SetString(buffer, 0, MR::getStringLengthWithMessageTag(buffer));
    }

    void initTextBoxPane(nw4r::lyt::TextBox* pTextBox, const char* pMessageId, u32 allocSize) {
        CustomTagProcessor* processor = new CustomTagProcessor(pTextBox);

        if (strncmp(pTextBox->mName, "Sha", 3) == 0) {
            processor->mIsShadow = true;
        } else {
            processor->mIsShadow = false;
        }

        if (strncmp(pTextBox->mName, "Txt", 3) == 0) {
            processor->mIsText = true;
        } else {
            processor->mIsText = false;
        }

        if (strncmp(pTextBox->mName, "Inf", 3) == 0) {
            processor->mIsInfo = true;
        } else {
            processor->mIsInfo = false;
        }

        pTextBox->mpTagProcessor = processor;

        const PetariChar16* message = nullptr;
        if (pMessageId != nullptr) {
            message = MR::getLayoutMessageDirect(pMessageId);
        }

        if (NativeStationedG2::active() && pMessageId != nullptr && message == nullptr) {
            OSPanic(__FILE__, __LINE__, "SB4 layout message missing: %s", pMessageId);
        }

        if (message != nullptr) {
            reallocateTextBoxMessage(pTextBox, MR::getStringLengthWithMessageTag(message));
            setTextBoxMessage(pTextBox, message);
        } else {
            reallocateTextBoxMessage(pTextBox, allocSize - 1);
            if (NativeStationedG2::active()) {
                // G2 8047B230..254: AllocStringBuffer(allocSize), then the
                // original literal directly. No width-based stack mutation.
                setTextBoxMessage(pTextBox, u"XXXXXXXX");
                return;
            }
            s32 maxNumChars = pTextBox->mSize.width / pTextBox->mFontSize.width;
            PetariChar16 defaultStr[] = u"XXXXXXXX";

            s32 end = maxNumChars <= 9 ? maxNumChars : 9;
            defaultStr[end] = u'\0';
            setTextBoxMessage(pTextBox, defaultStr);
        }
    }

    void reallocateTextBoxMessage(nw4r::lyt::TextBox* pTextBox, u32 allocSize) {
        pTextBox->AllocStringBuffer(allocSize + 1);
    }
};  // namespace LayoutCoreUtil

namespace MR {
    void convertScreenPosToLayoutPos(TVec2f* pLayoutPos, const TVec2f& rScreenPos) {
        pLayoutPos->x = rScreenPos.x * 608.0f / MR::getScreenWidth() - 304.0f;
        pLayoutPos->y = -(rScreenPos.y * MR::getScreenHeight() / MR::getScreenHeight() - (MR::getScreenHeight() * 0.5f));
    }

    void convertLayoutPosToScreenPos(TVec2f* pScreenPos, const TVec2f& rLayoutPos) {
        pScreenPos->x = rLayoutPos.x * MR::getScreenWidth() / 608.0f + MR::getScreenWidth() * 0.5f;
        pScreenPos->y = MR::getScreenHeight() * 0.5f + -rLayoutPos.y * MR::getScreenHeight() / MR::getScreenHeight();
    }

    void convertPaneLocalPosToScreenPos(TVec2f* pScreenPos, const nw4r::lyt::Pane* pPane, const TVec2f& rLocalPos) {
#ifdef PETARI_NATIVE
        if (!pPane) { pScreenPos->zero(); return; }
#endif
        TVec3f pos(rLocalPos);
        TVec3f layoutPos;
        PSMTXMultVec(pPane->mGlbMtx, pos, layoutPos);
        convertLayoutPosToScreenPos(pScreenPos, layoutPos);
    }
};  // namespace MR
