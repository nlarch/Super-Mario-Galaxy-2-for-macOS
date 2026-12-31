#pragma once
#include "MessageTags.hpp"
#include <cstddef>
#include <cstdint>
namespace ReplaceTagProcessor {
enum class MsbtStatus { Ok, Truncated, UnsupportedTag, InvalidPicture, Capacity, InvalidArgument, MissingPlayerContext };
struct MsbtResult { MsbtStatus status; std::size_t written, pictureCalls, playerQueries; };
// Original body8048CA00, typed source extent/capacity and a LAZY real player query.
using LuigiQuery = bool(*)(void*);
MsbtResult ReplaceMsbtBounded(std::uint16_t*,std::size_t,galaxy2::message::Text,LuigiQuery,void*);
}
