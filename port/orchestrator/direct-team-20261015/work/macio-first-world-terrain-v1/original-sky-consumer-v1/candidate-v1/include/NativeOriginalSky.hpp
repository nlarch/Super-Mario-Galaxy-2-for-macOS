#pragma once
#include <cstdint>
class StageDataHolder;
class Sky;
namespace NativeOriginalSky {
Sky* initialize(StageDataHolder& root,std::uint64_t generation);
void reportAfterCalc(const Sky&,std::uint64_t generation,std::uint64_t controls);
}
