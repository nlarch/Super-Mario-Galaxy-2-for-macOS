#pragma once
#include <cstddef>
#include <cstdint>
namespace galaxy2 { namespace message {
enum class Format : std::uint8_t { BmgHost, MsbtHost };
enum class Status : std::uint8_t {
    Ok, Terminator, PageBoundary, InvalidArgument, Truncated,
    MalformedTag, OutOfRange, WrongMarker, UnsupportedCloseTag
};
struct Text {
    const std::uint16_t* units;
    std::size_t unitCount;
    Format format;
};
// Native MessageEditorMessageTag accessor block adapted only for proven G2
// header layout and host bounds. Input starts AFTER its control marker.
class Tag final {
public:
    Status init(Format format, const std::uint16_t* afterMarker, std::size_t availableUnits);
    std::uint16_t getGroup() const { return mGroup; }
    std::uint16_t getTag() const { return mTag; }
    bool isGroupTagId(std::uint16_t group, std::uint16_t tag) const {
        return mGroup == group && mTag == tag;
    }
    std::size_t getTagLength() const { return mSkipUnits * 2; }
    std::size_t getSkipLength() const { return mSkipUnits; }
    std::size_t getParamLength() const { return mParamBytes; }
    Status getParam8(std::size_t byteIndex, std::uint8_t&) const;
    Status getParam16(std::size_t index16, std::uint16_t&) const;
    Status getParam32(std::size_t index32, std::uint32_t&) const;
    // Byte-offset addressing as source; only an even offset has a host-unit pointer.
    Status getParamPtr(std::size_t byteOffset, const std::uint16_t*&) const;
private:
    const std::uint16_t* mParams = nullptr;
    std::size_t mParamBytes = 0, mSkipUnits = 0;
    std::uint16_t mGroup = 0, mTag = 0;
};
enum class TokenKind : std::uint8_t { Character, Tag, Terminator, UnsupportedCloseTag };
struct Token {
    TokenKind kind = TokenKind::Character;
    std::uint16_t code = 0;
    std::size_t consumedUnits = 0;
    Tag tag;
};
struct ScanResult {
    std::size_t lengthUnits = 0;
    std::size_t stopOffset = 0;
    Status stop = Status::InvalidArgument;
};
Status isNextTag(Text text, std::size_t offset, bool& result);
Status readToken(Text text, std::size_t offset, Token& result);
Status skipTag(Text text, std::size_t markerOffset, std::size_t& nextOffset);
Status scanSerializedLength(Text text, ScanResult& result);
const char* statusName(Status);
}}
