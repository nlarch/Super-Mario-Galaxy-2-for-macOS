#pragma once
#include "MessageTags.hpp"
namespace PetariNative {
// Implemented by the holder owner. True only for a pointer in a known source
// text extent. Returns that suffix with explicit provenance and proven bound.
// No arbitrary pointer dereference and no global registration is permitted.
bool resolveMessageText(const std::uint16_t* pointer, galaxy2::message::Text& suffix);
}
