#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/MovieSubtitlesDataTable.hpp"
#pragma once

#include <revolution/types.h>

/// @brief The general parameters for a subtitle.
struct SubtitlesMessageInfo {
    /// @brief A pointer to the null-terminated name of the subtitle message.
    /* 0x00 */ const char* mMessageID;

    /// @brief The number of frames to wait before displaying the subtitle.
    /* 0x04 */ s32 mStartStep;

    /// @brief The number of frames to display the subtitle for.
    /* 0x08 */ s32 mAppearTime;
};

/// @brief The general parameters for a movie's subtitles.
struct SubtitlesInfo {
    /// @brief A pointer to the null-terminated absolute path of the associated movie file.
    /* 0x00 */ const char* mMovieName;

    /// @brief An array of general parameters for each subtitle.
    /* 0x04 */ SubtitlesMessageInfo mMessageInfo[5];
};

namespace MovieSubtitlesUtil {
    const SubtitlesMessageInfo* getSubtitlesMessageInfo(const char*, s32);
    bool isExistSubtitles(const char*, s32);
    const char* getSubtitlesMessageId(const char*, s32);
    s32 getSubtitlesStartStep(const char*, s32);
    s32 getSubtitlesAppearTime(const char*, s32);
    s32 getSubtitlesMessageNum(const char*);
};  // namespace MovieSubtitlesUtil
