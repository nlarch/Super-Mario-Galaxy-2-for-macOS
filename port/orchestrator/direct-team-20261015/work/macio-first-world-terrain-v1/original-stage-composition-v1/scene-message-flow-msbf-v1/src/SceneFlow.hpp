#pragma once
#include <cstddef>
#include <cstdint>
#include "NativeSceneMessages.hpp"
#include "LMSMessage.hpp"
namespace NativeSceneMessages {
// Bounded, borrowed original MSBF sections. No node interpreter or G1 cast.
class Flow final {
public:
    Status initialize(const void*, std::size_t);
    Status find(const char* label, std::int32_t& index) const;
    std::uint16_t nodeCount() const { return mNodeCount; }
    std::uint16_t branchCount() const { return mBranchCount; }
private:
    const std::uint8_t* mFen = nullptr;
    std::size_t mFenSize = 0;
    std::uint16_t mNodeCount = 0, mBranchCount = 0;
    bool mReady = false;
};
struct DirectView {
    galaxy2::lms::TextView text{};
    galaxy2::lms::ByteView attribute{};
    std::int32_t index = -1;
};
Status directView(const Flow&, const galaxy2::lms::Message&, const char*, DirectView&);
}
