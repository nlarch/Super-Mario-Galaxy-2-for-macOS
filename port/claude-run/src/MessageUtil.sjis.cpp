#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/pointer-picture-v17/MessageUtil.cpp"
#include "NativeMessageLines.hpp"
#include "native_stationed_profile.hpp"
#include "Game/Util/MessageUtil.hpp"
#include "Game/Map/RaceManager.hpp"
#include "Game/NPC/TalkMessageInfo.hpp"
#include "Game/Screen/MessageTagSkipTagProcessor.hpp"
#include "Game/System/MessageHolder.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include <cstdio>
#ifdef PETARI_NATIVE
#include "MessageTextAdapters.hpp"
#endif

#define MESSAGE_ID_BUFFER_SIZE 256

namespace MR {
    const PetariChar16* getSystemMessageDirect(const char* pMessageId) {
        TalkMessageInfo messageInfo = TalkMessageInfo();

        MessageSystem::getSystemMessageDirect(&messageInfo, pMessageId);

        return reinterpret_cast< PetariChar16* >(messageInfo._0);
    }

    const PetariChar16* getGameMessageDirect(const char* pMessageId) {
        TalkMessageInfo messageInfo = TalkMessageInfo();

        MessageSystem::getGameMessageDirect(&messageInfo, pMessageId);

        return reinterpret_cast< PetariChar16* >(messageInfo._0);
    }

    const PetariChar16* getLayoutMessageDirect(const char* pMessageId) {
        TalkMessageInfo messageInfo = TalkMessageInfo();

        MessageSystem::getLayoutMessageDirect(&messageInfo, pMessageId);

        return reinterpret_cast< PetariChar16* >(messageInfo._0);
    }

    const PetariChar16* getCurrentGalaxyNameOnCurrentLanguage() {
        return getGalaxyNameOnCurrentLanguage(getCurrentStageName());
    }

    const PetariChar16* getCurrentGalaxyNameShortOnCurrentLanguage() {
        return getGalaxyNameShortOnCurrentLanguage(getCurrentStageName());
    }

    const PetariChar16* getCurrentScenarioNameOnCurrentLanguage() {
        s32 selectedScenarioNo = getCurrentSelectedScenarioNo();
        s32 scenarioNo = selectedScenarioNo != -1 ? selectedScenarioNo : getCurrentScenarioNo();

        return getScenarioNameOnCurrentLanguage(getCurrentStageName(), scenarioNo);
    }

    const PetariChar16* getRaceNameOnCurrentLanguage(int raceId) {
        return getGameMessageDirect(RaceManagerFunction::getRaceMessageId(raceId));
    }

    bool isExistGameMessage(const char* pMessageId) {
        TalkMessageInfo messageInfo = TalkMessageInfo();

        return MessageSystem::getGameMessageDirect(&messageInfo, pMessageId) &&
               getStringLengthWithMessageTag(reinterpret_cast< PetariChar16* >(messageInfo._0)) != 0;
    }

    const PetariChar16* getMessageLine(PetariChar16* pDst, u32 capacity, const PetariChar16* pMessage, u32 line) {
#ifdef PETARI_NATIVE
        PetariNative::rejectMsbtSemanticTags(pMessage,"MR::getMessageLine");
#endif
        u32 currentLine = 0;

        while (*pMessage != 0) {
            if (currentLine == line) {
                break;
            }

            if (*pMessage == 0x1A) {
                pMessage++;
                MessageEditorMessageTag tag(pMessage);
                pMessage += tag.getSkipLength();

                if (tag.isGroupTagId(1, 1)) {
                    break;
                }
            } else {
                if (*pMessage == u'\n') {
                    currentLine++;
                }

                pMessage++;
            }
        }

        for (u32 count = 0; count < capacity; count++) {
            if (*pMessage == 0x1A) {
                *pDst++ = *pMessage++;
                MessageEditorMessageTag tag(pMessage);

                for (s32 i = 0; i < static_cast< s32 >(tag.getSkipLength()); i++) {
                    *pDst = *pMessage;
                    pMessage++;
                    pDst++;
                }
            }

            if (*pMessage == u'\n' || *pMessage == 0) {
                break;
            }

            *pDst = *pMessage;

            if (count < capacity - 1) {
                pDst++;
                pMessage++;
            }
        }

        *pDst = 0;
        return pDst;
    }

    s32 countMessageLine(const PetariChar16* pMessage) {
#ifdef PETARI_NATIVE
        galaxy2::message::Text source{};
        if(NativeStationedG2::active() && PetariNative::resolveMessageText(reinterpret_cast<const std::uint16_t*>(pMessage),source)) {
            const auto lines=PetariNative::countMsbtLines(source);
            if(lines.status!=galaxy2::message::Status::Ok)
                OSPanic(__FILE__,__LINE__,"MSBT source line count refused: status=%u",unsigned(lines.status));
            return static_cast<s32>(lines.count);
        }
        PetariNative::rejectMsbtSemanticTags(pMessage,"MR::countMessageLine");
#endif
        s32 count = 1;

        while (*pMessage != 0) {
            if (*pMessage == 0x1A) {
                pMessage++;
                MessageEditorMessageTag tag(pMessage);
                pMessage += tag.getSkipLength();

                if (tag.isGroupTagId(1, 1)) {
                    break;
                }
            } else {
                if (*pMessage == u'\n') {
                    count++;
                }

                pMessage++;
            }
        }

        return count;
    }

    s32 countMessageChar(const PetariChar16* pMessage) {
#ifdef PETARI_NATIVE
        PetariNative::rejectMsbtSemanticTags(pMessage,"MR::countMessageChar");
#endif
        if (pMessage == nullptr) {
            return 0;
        }

        s32 count = 0;

        while (*pMessage != 0) {
            if (*pMessage == 0x1A) {
                pMessage++;
                MessageEditorMessageTag tag(pMessage);
                pMessage += tag.getSkipLength();

                if (tag.getGroup() == 3) {
                    count++;
                } else if (tag.getGroup() == 6) {
#ifdef PETARI_NATIVE
                    count += countMessageFigure(tag.getParam32(0));
#else
                    count += countMessageFigure(*reinterpret_cast< const s32* >(tag.getParamPtr(0)));
#endif
                } else if (tag.getGroup() == 5) {
                    count += 3;
                } else if (tag.getGroup() == 11) {
                    count += 2;
                } else if (tag.getGroup() == 7) {
#ifdef PETARI_NATIVE
                    count += countMessageChar(tag.getArgString());
#else
                    count += countMessageChar(*reinterpret_cast< const PetariChar16* const* >(tag.getParamPtr(0)));
#endif
                } else if (tag.isGroupTagId(1, 1)) {
                    break;
                }
            } else {
                pMessage++;
                count++;
            }
        }

        return count;
    }

    s32 countMessageFigure(s32 value) {
        u32 magnitude = MR::abs(value);
        s32 count = 1;

        while ((magnitude /= 10) != 0) {
            count++;
        }

        return count;
    }

    const PetariChar16* getNextMessagePage(const PetariChar16* pMessage) {
#ifdef PETARI_NATIVE
        galaxy2::message::Text msbt{};
        if(PetariNative::msbtSuffix(pMessage,msbt)) {
            std::size_t offset=0;
            while(true) {
                bool next=false;
                if(galaxy2::message::isNextTag(msbt,offset,next)!=galaxy2::message::Status::Ok) return nullptr;
                if(next) {
                    std::size_t after=offset;
                    if(galaxy2::message::skipTag(msbt,offset,after)!=galaxy2::message::Status::Ok) return nullptr;
                    if(after<msbt.unitCount&&msbt.units[after]==0x0a) ++after;
                    return reinterpret_cast<const PetariChar16*>(msbt.units+after);
                }
                galaxy2::message::Token token;
                if(galaxy2::message::readToken(msbt,offset,token)!=galaxy2::message::Status::Ok) return nullptr;
                offset+=token.consumedUnits;
            }
        }
#endif
        while (*pMessage != 0) {
            if (*pMessage == 0x1A) {
                pMessage++;
                MessageEditorMessageTag tag(pMessage);
                pMessage += tag.getSkipLength();

                if (tag.isGroupTagId(1, 1)) {
                    if (*pMessage == u'\n') {
                        pMessage++;
                    }

                    return pMessage;
                }
            } else {
                pMessage++;
            }
        }

        return nullptr;
    }

    const PetariChar16* getGalaxyNameOnCurrentLanguage(const char* pGalaxyName) {
        char messageId[MESSAGE_ID_BUFFER_SIZE];
        snprintf(messageId, sizeof(messageId), "GalaxyName_%s", pGalaxyName);

        return getGameMessageDirect(messageId);
    }

    const PetariChar16* getGalaxyNameShortOnCurrentLanguage(const char* pGalaxyName) {
        char messageId[MESSAGE_ID_BUFFER_SIZE];
        snprintf(messageId, sizeof(messageId), "GalaxyNameShort_%s", pGalaxyName);

        return getGameMessageDirect(messageId);
    }

    const PetariChar16* getScenarioNameOnCurrentLanguage(const char* pGalaxyName, s32 scenarioNo) {
        char messageId[MESSAGE_ID_BUFFER_SIZE];
        snprintf(messageId, sizeof(messageId), "ScenarioName_%s%d", pGalaxyName, scenarioNo);

        return getGameMessageDirect(messageId);
    }

    void getLayoutMessageID(char* pDst, const char* pSuperMessageId, const char* pSubMessageId) {
        snprintf(pDst, MESSAGE_ID_BUFFER_SIZE, NativeStationedG2::active() ? "%s_%s" : "Layout_%s%s", pSuperMessageId, pSubMessageId);
    }

    void makeCometMessageID(char* pDst, u32 bufferSize, const char* pCometName) {
        snprintf(pDst, bufferSize, "CometName_%s", pCometName);
    }
};  // namespace MR
