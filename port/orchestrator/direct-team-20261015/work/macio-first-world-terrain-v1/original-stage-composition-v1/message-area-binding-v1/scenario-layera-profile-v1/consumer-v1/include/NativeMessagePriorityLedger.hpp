#pragma once
#include "NativeCompositionPipeScene.hpp"
class AreaObj;
class JMapInfo;
namespace NativeOriginalStageComposition {
struct MessagePriorityRecord {
    const AreaObj* actor = nullptr;
    const JMapInfo* info = nullptr;
    int row = -1;
    unsigned profile = ~0u;
    int priority = -1;
    EarthenPipeSceneBinding binding{};
};
inline bool messagePriorityCanRegister(const MessagePriorityRecord* records, unsigned count,
                                      const MessagePriorityRecord& value) {
    if (!records || count >= 9 || !value.actor || !value.info || value.row < 0 || value.profile >= 9 ||
        !value.binding.initializer || !value.binding.generation ||
        !value.binding.messages.owner || !value.binding.messages.epoch) return false;
    for (unsigned i = 0; i < count; ++i) {
        if (records[i].actor == value.actor ||
            (records[i].info == value.info && records[i].row == value.row) ||
            records[i].profile == value.profile) return false;
    }
    return true;
}
inline int messagePriorityRecordIndex(const MessagePriorityRecord* records, unsigned count, const AreaObj* actor) {
    if (!records || !actor || count > 9) return -1;
    for (unsigned i = 0; i < count; ++i) if (records[i].actor == actor) return static_cast<int>(i);
    return -1;
}
}
