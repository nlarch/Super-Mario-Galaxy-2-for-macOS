#pragma once
#include "NativeScenarioDreamerDeadCountAreaBinding.hpp"
#include "Game/Util/JMapInfo.hpp"
#include <cstdint>
#include <cstring>
namespace NativeScenarioDreamerDeadCountAreaDetail {
struct OriginalRow { int row,count,zone; const char* zoneName; const char* member; bool loadsCommon; int values[22]; std::uint32_t bits[9]; };
inline constexpr const char* intKeys[]={"l_id","Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7","SW_APPEAR","SW_A","SW_B","SW_AWAKE","FollowId","AreaShapeNo","CommonPath_ID","ClippingGroupId","GroupId","DemoGroupId","MapParts_ID","Obj_ID","Priority"};
inline constexpr const char* floatKeys[]={"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"};
inline constexpr OriginalRow originals[]={
 {3,4,3,"SorajimaBossZone","/jmp/placement/common/areaobjinfo",false,{3,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1},{0x00000000u,0xc5126ed6u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x40a00000u,0x40a00000u,0x40a00000u}},
};
inline int match(const JMapInfoIter& row,NativeOriginalStageComposition::ScenarioDreamerDeadCountAreaProfile& out){
 out={};
 if(!row.isValid()||!row.mInfo||row.mInfo->getNumFields()!=32)return -1;
 const char* name=nullptr;
 if(!row.getValue("name",&name)||!name||std::strcmp(name,"DreamerDeadCountArea"))return -1;
 if(row.mInfo->searchItemInfo("SW_DEAD")>=0||row.mInfo->searchItemInfo("SW_PARAM")>=0)return -1;
 int values[22];std::uint32_t bits[9];
 for(unsigned i=0;i<22;++i)if(!row.getValue(intKeys[i],&values[i]))return -1;
 for(unsigned i=0;i<9;++i){float f=0;if(!row.getValue(floatKeys[i],&f))return -1;std::memcpy(&bits[i],&f,4);}
 for(unsigned i=0;i<1;++i){
  const auto& e=originals[i];if(row.mIndex!=e.row||row.mInfo->getNumEntries()!=e.count)continue;
  bool same=true;for(unsigned k=0;k<22;++k)if(values[k]!=e.values[k])same=false;
  for(unsigned k=0;k<9;++k)if(bits[k]!=e.bits[k])same=false;
  if(!same)continue;
  out.tupleIndex=i;out.expectedZone=e.zone;out.expectedZoneName=e.zoneName;out.expectedMember=e.member;out.expectedOwnerLoadsCommon=e.loadsCommon;out.rawForm=0;out.nativeForm=1;
  return static_cast<int>(i);
 }
 return -1;
}
}
