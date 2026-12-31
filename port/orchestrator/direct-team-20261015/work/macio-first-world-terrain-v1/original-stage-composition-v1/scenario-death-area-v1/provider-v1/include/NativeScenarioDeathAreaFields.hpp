#pragma once
#include "NativeScenarioDeathAreaBinding.hpp"
#include "Game/Util/JMapInfo.hpp"
#include <cstdint>
#include <cstring>
namespace NativeScenarioDeathAreaDetail {
struct OriginalRow { int row,count,zone; const char* zoneName; const char* member; bool loadsCommon; int values[22]; std::uint32_t bits[9]; };
inline constexpr const char* intKeys[]={"l_id","Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7","SW_APPEAR","SW_A","SW_B","SW_AWAKE","FollowId","AreaShapeNo","CommonPath_ID","ClippingGroupId","GroupId","DemoGroupId","MapParts_ID","Obj_ID","Priority"};
inline constexpr const char* floatKeys[]={"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"};
inline constexpr OriginalRow originals[]={
 {0,1,9,"PetitPorterAZone","/jmp/placement/common/areaobjinfo",false,{4,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1},{0xc194529du,0xc4681c19u,0x442512e0u,0x00000000u,0x00000000u,0x00000000u,0x410b851fu,0x3eaedf83u,0x410d47aeu}},
};
inline int match(const JMapInfoIter& row,NativeOriginalStageComposition::ScenarioDeathAreaProfile& out){
 out={};
 if(!row.isValid()||!row.mInfo||row.mInfo->getNumFields()!=32)return -1;
 const char* name=nullptr;
 if(!row.getValue("name",&name)||!name||std::strcmp(name,"DeathArea"))return -1;
 if(row.mInfo->searchItemInfo("SW_DEAD")>=0||row.mInfo->searchItemInfo("SW_PARAM")>=0)return -1;
 int values[22];std::uint32_t bits[9];
 for(unsigned i=0;i<22;++i)if(!row.getValue(intKeys[i],&values[i]))return -1;
 for(unsigned i=0;i<9;++i){float f=0;if(!row.getValue(floatKeys[i],&f))return -1;std::memcpy(&bits[i],&f,4);}
 for(unsigned i=0;i<1;++i){
  const auto& e=originals[i];if(row.mIndex!=e.row||row.mInfo->getNumEntries()!=e.count)continue;
  bool same=true;for(unsigned k=0;k<22;++k)if(values[k]!=e.values[k])same=false;
  for(unsigned k=0;k<9;++k)if(bits[k]!=e.bits[k])same=false;
  if(!same)continue;
  out.tupleIndex=i;out.expectedZone=e.zone;out.expectedZoneName=e.zoneName;out.expectedMember=e.member;out.expectedOwnerLoadsCommon=e.loadsCommon;
  return static_cast<int>(i);
 }
 return -1;
}
}
