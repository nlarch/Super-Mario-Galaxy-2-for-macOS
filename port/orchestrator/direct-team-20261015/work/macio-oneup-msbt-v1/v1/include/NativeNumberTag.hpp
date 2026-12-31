#pragma once
#include "NativePictureRender.hpp"
#include "MessageTags.hpp"
#include <cstddef>
#include <cstdint>
namespace PetariNative {
// Owning TextBox host units; no registry and no C-string scan inside payloads.
galaxy2::message::Status setMsbtArgNumber(std::uint16_t* units, std::size_t count,
    std::int32_t number, std::int32_t index, std::size_t& changed);
CustomTagProcessor::Operation processMsbtNumber(CustomTagProcessor*, nw4r::ut::Rect*, CustomTagProcessor::ContextType*);
}
