#pragma once
#include "NativeScenarioMessageAreaProfile.hpp"
#include "Game/Util/JMapInfo.hpp"
#include <cstdint>
#include <cstring>
namespace NativeScenarioMessageAreaDetail {
struct OriginalRow { int row, count, zone; const char* zoneName; const char* member; int values[22]; std::uint32_t bits[9]; };
inline constexpr const char* intKeys[]={"l_id","Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7","SW_APPEAR","SW_A","SW_B","SW_AWAKE","FollowId","AreaShapeNo","CommonPath_ID","ClippingGroupId","GroupId","DemoGroupId","MapParts_ID","Obj_ID","Priority"};
inline constexpr const char* floatKeys[]={"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"};
inline constexpr OriginalRow originals[]={
 {0,3,6,"HoleSphere3Zone","/jmp/placement/layera/areaobjinfo",{45,1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,2},{0x448148d6u,0xc2e7bd5bu,0xc4fc0d4fu,0x43340000u,0xc1c00000u,0xb60637bdu,0x403851ecu,0x403851ecu,0x401b36d2u}},
 {0,2,6,"HoleSphere3Zone","/jmp/placement/layerc/areaobjinfo",{51,10,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,3,-1,-1,-1,-1,-1,-1,-1},{0x00000000u,0xc4c1c000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x3fa66666u,0x3fc00000u,0x3fa66666u}},
};
inline int match(const JMapInfoIter& row,NativeOriginalStageComposition::ScenarioMessageAreaProfile& out){
 out={};
 if(!row.isValid()||!row.mInfo||row.mInfo->getNumFields()!=32)return -1;
 const char* name=nullptr;
 if(!row.getValue("name",&name)||!name||std::strcmp(name,"MessageArea"))return -1;
 if(row.mInfo->searchItemInfo("SW_DEAD")>=0||row.mInfo->searchItemInfo("SW_PARAM")>=0)return -1;
 int values[22];std::uint32_t bits[9];
 for(unsigned i=0;i<22;++i)if(!row.getValue(intKeys[i],&values[i]))return -1;
 for(unsigned i=0;i<9;++i){float f=0;if(!row.getValue(floatKeys[i],&f))return -1;std::memcpy(&bits[i],&f,4);}
 for(unsigned i=0;i<2;++i){
  const auto& expected=originals[i];if(row.mIndex!=expected.row||row.mInfo->getNumEntries()!=expected.count)continue;
  bool same=true;
  for(unsigned k=0;k<22;++k)if(values[k]!=expected.values[k])same=false;
  for(unsigned k=0;k<9;++k)if(bits[k]!=expected.bits[k])same=false;
  if(!same)continue;
  out.tupleIndex=i;out.expectedZone=expected.zone;out.expectedZoneName=expected.zoneName;out.expectedMember=expected.member;
  return static_cast<int>(i);
 }
 return -1;
}
}
