#pragma once
#include "Game/Util/JMapInfo.hpp"
#include <cstring>
#include <cstdint>
namespace NativeOriginalStageComposition::ScenarioViewProfileDetail {
struct Tuple {int row;int integers[22];std::uint32_t floats[9];};
inline constexpr const char* integerFields[] = {"l_id","Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7","Priority","SW_APPEAR","SW_A","SW_B","SW_AWAKE","FollowId","AreaShapeNo","CommonPath_ID","ClippingGroupId","GroupId","DemoGroupId","MapParts_ID","Obj_ID"};
inline constexpr const char* floatFields[] = {"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"};
inline constexpr Tuple tuples[] = {
{0,{29,10,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,-1,-1,-1,-1,-1,10},{0xc6ce4000u,0xc58ca000u,0xc6a2e400u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u}},
{2,{24,100,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,-1,-1,-1,-1,-1,-1},{0xc748fa00u,0x45f37000u,0x4671e000u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u}},
{3,{31,53,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1},{0xc6cab3cau,0xc603f5efu,0xc71d2b72u,0x43340000u,0xbfe972d6u,0x43340000u,0x40a00000u,0x40a00000u,0x40a00000u}},
{4,{35,50,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,-1,-1,-1,-1,-1,10},{0xc6cd3293u,0xc5929000u,0xc69ab7f6u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u}},
{5,{36,60,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,-1,-1,-1,-1,-1,85},{0x452fa000u,0xc5857000u,0xc6b41400u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u}},
{6,{37,70,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,-1,-1,-1,-1,-1,87},{0xc4886f72u,0xc5d9636fu,0xc6e4cd5au,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u}},
{7,{39,90,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,-1,-1,-1,-1,-1,63},{0xc6be6598u,0xc5c26c84u,0xc71dec28u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u}},
{8,{25,101,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,-1,-1,-1,-1,-1,21},{0x4630b800u,0xc3b90000u,0x45aaa000u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u}},
{9,{47,110,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,-1,-1,-1,-1,-1,21},{0x4630b800u,0xc3b90000u,0x45aaa000u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u}},
};
inline int exactTupleIndex(const JMapInfoIter& iter){
 if(!iter.isValid()||!iter.mInfo||iter.mInfo->getNumEntries()!=10)return -1;
 const char* name=nullptr;if(!iter.getValue("name",&name)||!name||std::strcmp(name,"ViewGroupCtrlArea"))return -1;
 for(unsigned index=0;index<9;++index){const auto& t=tuples[index];if(iter.mIndex!=t.row)continue;
  for(unsigned f=0;f<sizeof(integerFields)/sizeof(*integerFields);++f){int value=0;if(!iter.getValue(integerFields[f],&value)||value!=t.integers[f])return -1;}
  for(unsigned f=0;f<9;++f){float value=0;std::uint32_t bits=0;if(!iter.getValue(floatFields[f],&value))return -1;std::memcpy(&bits,&value,sizeof(bits));if(bits!=t.floats[f])return -1;}
  return static_cast<int>(index);
 }return -1;
}
}
