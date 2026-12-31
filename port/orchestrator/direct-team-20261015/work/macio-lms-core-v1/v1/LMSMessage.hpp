#pragma once
#include <cstddef>
#include <cstdint>

namespace galaxy2 { namespace lms {
// All callbacks and their user state must outlive Message; allocation never falls
// back to another heap. The caller retains the original archive buffer.
struct Allocator {
    void* user;
    void* (*allocate)(void* user, std::size_t bytes, std::size_t alignment);
    void (*release)(void* user, void* allocation);
};
enum class Status : std::uint8_t {
    Ok, NotInitialized, InvalidArgument, Truncated, InvalidHeader,
    UnsupportedByteOrder, UnsupportedEncoding, MalformedBlock, NoMemory,
    MissingLabelBlock, MissingTextBlock, MissingAttributeBlock,
    LabelNotFound, IndexOutOfRange
};
struct ByteView { const std::uint8_t* data = nullptr; std::size_t size = 0; };
// Exact TXT2 offset-bounded span, including terminator/padding within that span.
// units are endian-decoded 16-bit values; rawBE preserves tag payload bytes.
// No Unicode normalization, BMG conversion, tag stripping or C-string scan.
struct TextView {
    const std::uint16_t* units = nullptr;
    std::size_t unitCount = 0;
    const std::uint8_t* rawBE = nullptr;
    std::size_t byteCount = 0;
};
class Message final {
public:
    Message() = default;
    ~Message();
    Message(const Message&) = delete;
    Message& operator=(const Message&) = delete;
    Status init(const void* original, std::size_t provenSize, Allocator allocator);
    void reset();
    bool initialized() const { return mInitialized; }
    Status findIndex(const char* label, std::int32_t& index) const;
    Status text(std::int32_t index, TextView& result) const;
    Status textByLabel(const char* label, TextView& result) const;
    Status attribute(std::int32_t index, ByteView& result) const;
    ByteView attributeBody() const;
    ByteView original() const { return {mOriginal, mOriginalSize}; }
    std::uint32_t textCount() const { return mTextCount; }
    std::uint32_t attributeCount() const { return mAttributeCount; }
    std::uint32_t attributeStride() const { return mAttributeStride; }
    static const char* statusName(Status);
private:
    struct Block {
        const std::uint8_t* data;
        std::size_t size;
        char name[4];
        std::uint16_t reserved;
    };
    const Block* block(std::int32_t) const;
    Status validate();
    Allocator mAllocator{};
    const std::uint8_t* mOriginal = nullptr;
    std::size_t mOriginalSize = 0;
    Block* mBlocks = nullptr;
    std::uint16_t* mTextUnits = nullptr;
    std::uint16_t mBlockCount = 0;
    std::int32_t mLabels = -1, mTexts = -1, mAttributes = -1;
    std::uint32_t mTextCount = 0, mAttributeCount = 0, mAttributeStride = 0;
    bool mInitialized = false;
};
}}
