#pragma once
#include "MessageTags.hpp"
#include <cstdint>
namespace PetariNative {
struct MessageLines { galaxy2::message::Status status; std::uint32_t count; };
MessageLines countMsbtLines(galaxy2::message::Text);
}
