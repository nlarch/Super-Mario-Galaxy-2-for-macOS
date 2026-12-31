#pragma once
#include "Game/Screen/CustomTagProcessor.hpp"
#include <nw4r/ut/Font.h>
namespace PetariNative {
// Explicit MSBT owner: the actual CustomTagProcessor/TextBox buffer, not a registry.
CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor*,nw4r::ut::Rect*,CustomTagProcessor::ContextType*,nw4r::ut::Font&);
}
