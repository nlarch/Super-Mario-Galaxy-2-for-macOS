#pragma once
#include "Game/Util/JMapInfo.hpp"
class ResourceHolder;
namespace NativeOriginalTakobo {
enum class TableStatus : unsigned { Matched, MissingResource, UnsupportedData };
struct Tables { JMapInfo actor,sensor,switches,shadow,anim,item,reaction,flags; };
TableStatus attachExactTables(ResourceHolder&,bool ink,Tables&);
struct ItemRecord {
 const char* action=nullptr;
 const char* joint=nullptr;
 int count=1;
 enum class Kind : unsigned { None,Coin,StarPiece } kind=Kind::None;
 int units=0;
};
bool parseSourceItems(const JMapInfo&,ItemRecord (&)[3]);
}
