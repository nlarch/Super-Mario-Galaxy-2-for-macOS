#pragma once
#include <cstdint>
namespace PetariNative {
enum class StartupSaveState : std::uint8_t { Other, Inactive, PreLoad, CheckEnableToCreate };
// Frame-owner read only. Actual SaveDataHandleSequence Nerves; no registry.
StartupSaveState readNativeStartupSaveState();
}
