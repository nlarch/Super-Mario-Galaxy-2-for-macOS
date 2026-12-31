#pragma once
#include "NativeScenarioSwitchAreaProfile.hpp"
#include "Game/Util/JMapInfo.hpp"
#include <cstdint>
#include <cstring>
namespace NativeScenarioSwitchAreaDetail {
struct OriginalRow { int row,count,zone; const char* zoneName; const char* member; bool loadsCommon; int values[22]; std::uint32_t bits[9]; };
inline constexpr const char* intKeys[]={"l_id","Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7","SW_APPEAR","SW_A","SW_B","SW_AWAKE","FollowId","AreaShapeNo","CommonPath_ID","ClippingGroupId","GroupId","DemoGroupId","MapParts_ID","Obj_ID","Priority"};
inline constexpr const char* floatKeys[]={"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"};
inline constexpr OriginalRow originals[]={
 {1,3,6,"HoleSphere3Zone","/jmp/placement/layera/areaobjinfo",true,{39,-1,-1,-1,-1,-1,-1,-1,-1,-1,11,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1},{0xc48b4a93u,0xc4329fcau,0xc46e8415u,0x00000000u,0x00000000u,0x00000000u,0x3f000000u,0x3f000000u,0x3f000000u}},
 {1,2,6,"HoleSphere3Zone","/jmp/placement/layerc/areaobjinfo",true,{54,0,-1,-1,-1,-1,-1,-1,-1,-1,18,-1,-1,-1,3,-1,-1,-1,-1,-1,-1,-1},{0xc4c80000u,0xc3c02667u,0x43160000u,0xc3340000u,0x00000000u,0x00000000u,0x3f47ae14u,0x3f8ccccdu,0x3f47ae14u}},
 {0,4,3,"SorajimaBossZone","/jmp/placement/common/areaobjinfo",false,{0,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1,-1,2,-1,-1,-1,-1,-1,-1,-1},{0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x40400000u,0x40400000u,0x40400000u}},
 {0,3,7,"CylinderPlanetZone","/jmp/placement/common/areaobjinfo",false,{1,-1,-1,-1,-1,-1,-1,-1,-1,-1,10,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1},{0x442f0000u,0x446d8000u,0x44480000u,0x80000000u,0x42b40000u,0xc2100000u,0x3f4ccccdu,0x3f4ccccdu,0x3f4ccccdu}},
 {1,3,7,"CylinderPlanetZone","/jmp/placement/common/areaobjinfo",false,{2,-1,-1,-1,-1,-1,-1,-1,-1,-1,36,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1},{0x43fa0000u,0x43af0000u,0xc541c000u,0x00000000u,0x00000000u,0xc2640896u,0x3f800000u,0x3f800000u,0x3f800000u}},
 {2,3,7,"CylinderPlanetZone","/jmp/placement/common/areaobjinfo",false,{3,-1,-1,-1,-1,-1,-1,-1,-1,-1,36,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1},{0xc4e74000u,0x43af0000u,0xc5480000u,0x00000000u,0x80000000u,0xc2d4452cu,0x40000000u,0x40000000u,0x3f800000u}},
};
inline int match(const JMapInfoIter& row,NativeOriginalStageComposition::ScenarioSwitchAreaProfile& out){
 out={};
 if(!row.isValid()||!row.mInfo||row.mInfo->getNumFields()!=32)return -1;
 const char* name=nullptr;
 if(!row.getValue("name",&name)||!name||std::strcmp(name,"SwitchArea"))return -1;
 if(row.mInfo->searchItemInfo("SW_DEAD")>=0||row.mInfo->searchItemInfo("SW_PARAM")>=0)return -1;
 int values[22];std::uint32_t bits[9];
 for(unsigned i=0;i<22;++i)if(!row.getValue(intKeys[i],&values[i]))return -1;
 for(unsigned i=0;i<9;++i){float f=0;if(!row.getValue(floatKeys[i],&f))return -1;std::memcpy(&bits[i],&f,4);}
 for(unsigned i=0;i<6;++i){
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
