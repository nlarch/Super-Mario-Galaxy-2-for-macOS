#pragma once
#include "Game/Util/JMapInfo.hpp"
#include <cstdint>
#include <cstring>
namespace NativeScenarioSpinDriverRows {
struct Field {std::uint32_t hash,mask;unsigned offset,shift,type;};
static const Field fields[]={
 {3373707u,4294967295u,132,0,6},
 {3312078u,4294967295u,40,0,0},
 {149537538u,4294967295u,44,0,0},
 {149537539u,4294967295u,48,0,0},
 {149537540u,4294967295u,52,0,0},
 {149537541u,4294967295u,56,0,0},
 {149537542u,4294967295u,60,0,0},
 {149537543u,4294967295u,64,0,0},
 {149537544u,4294967295u,68,0,0},
 {149537545u,4294967295u,72,0,0},
 {3715520728u,4294967295u,76,0,0},
 {1956510672u,4294967295u,80,0,0},
 {3228926303u,4294967295u,84,0,0},
 {2559270u,4294967295u,88,0,0},
 {2559271u,4294967295u,92,0,0},
 {1310233546u,4294967295u,96,0,0},
 {1323446994u,4294967295u,100,0,0},
 {563954530u,4294967295u,104,0,0},
 {2435067101u,4294967295u,0,0,2},
 {106854733u,4294967295u,4,0,2},
 {106854734u,4294967295u,8,0,2},
 {106854735u,4294967295u,12,0,2},
 {95592774u,4294967295u,16,0,2},
 {95592775u,4294967295u,20,0,2},
 {95592776u,4294967295u,24,0,2},
 {1910893251u,4294967295u,28,0,2},
 {1910893252u,4294967295u,32,0,2},
 {1910893253u,4294967295u,36,0,2},
 {2011274458u,4294967295u,108,0,0},
 {1951731061u,4294967295u,112,0,0},
 {293000201u,65535u,116,0,4},
 {1265634026u,65535u,118,0,4},
 {1264070840u,65535u,120,0,4},
 {1958081498u,65535u,122,0,4},
 {2385823863u,65535u,124,0,4},
 {2169076790u,65535u,126,0,4},
 {2355459459u,65535u,128,0,4},
 {2554913550u,65535u,130,0,4},
};
struct Row {int row,id; std::uint32_t values[38];};
static const Row rows[]={
 {0,85,{0x00000000u,0x00000055u,0x0000005au,0xffffffffu,0xffffffffu,0x00000003u,0xffffffffu,0x000000b4u,0xffffffffu,0x00000000u,0x0000000au,0x0000041au,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0x00000001u,0x3f800000u,0x452fa000u,0xc5857000u,0xc6b41400u,0xc1c90912u,0xc200e9bau,0x42263a25u,0x3f800000u,0x3f800000u,0x3f800000u,0xffffffffu,0xffffffffu,0x0000ffffu,0x00000011u,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu}},
 {7,87,{0x00000000u,0x00000057u,0x000000c8u,0xffffffffu,0x00000000u,0x00000003u,0xffffffffu,0x00000000u,0xffffffffu,0x00000000u,0x0000000cu,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0x3f800000u,0xc4886f72u,0xc5d9636fu,0xc6e4cd5au,0xc2aa00c3u,0xc31cba6cu,0x4296cefau,0x3f800000u,0x3f800000u,0x3f800000u,0xffffffffu,0x00000032u,0x0000ffffu,0x00000010u,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu}},
 {16,10,{0x00000000u,0x0000000au,0x0000012cu,0xffffffffu,0xffffffffu,0x00000003u,0xffffffffu,0xffffffffu,0xffffffffu,0x00000001u,0x00000003u,0x00000467u,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0x00000000u,0x3f800000u,0xc6ccb093u,0xc5929000u,0xc69b6bf6u,0x00000000u,0x42340000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u,0xffffffffu,0xffffffffu,0x0000ffffu,0x00000004u,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu}},
 {17,63,{0x00000000u,0x0000003fu,0x000000a0u,0xffffffffu,0xffffffffu,0x00000003u,0xffffffffu,0x00000000u,0xffffffffu,0xffffffffu,0x0000000du,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0xffffffffu,0x00000003u,0x3f800000u,0xc6bd1000u,0xc5c1c000u,0xc71e0200u,0x3649539cu,0x4308d309u,0x80000000u,0x3f800000u,0x3f800000u,0x3f800000u,0xffffffffu,0x00000050u,0x0000ffffu,0x0000000bu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu,0x0000ffffu}},
};
inline int match(const JMapInfoIter& row) {
 if(!row.isValid()||!row.mInfo->mData||row.mInfo->getNumEntries()!=32||row.mInfo->getNumFields()!=38)return -1;
 const auto* data=row.mInfo->mData;
 if(unsigned(data->mEntrySize)!=136)return -1;
 for(unsigned i=0;i<38;++i){
  const auto& a=data->mItems[i];const auto& e=fields[i];
  if(unsigned(a.mHash)!=e.hash||unsigned(a.mMask)!=e.mask||unsigned(a.mOffsData)!=e.offset||a.mShift!=e.shift||a.mType!=e.type)return -1;
 }
 int selected=-1;for(unsigned i=0;i<4;++i)if(rows[i].row==row.mIndex)selected=int(i);
 if(selected<0)return -1;
 const auto& expected=rows[selected];
 for(unsigned i=0;i<38;++i){
  if(fields[i].type==6){const char* text=nullptr;if(!row.mInfo->getValueFast(row.mIndex,int(i),&text)||!text||std::strcmp(text,"SuperSpinDriver"))return -1;}
  else if(fields[i].type==2){float value=0;std::uint32_t bits=0;if(!row.mInfo->getValueFast(row.mIndex,int(i),&value))return -1;std::memcpy(&bits,&value,sizeof(bits));if(bits!=expected.values[i])return -1;}
  else{u32 value=0;if(!row.mInfo->getValueFast(row.mIndex,int(i),&value)||value!=expected.values[i])return -1;}
 }
 return selected;
}
}
