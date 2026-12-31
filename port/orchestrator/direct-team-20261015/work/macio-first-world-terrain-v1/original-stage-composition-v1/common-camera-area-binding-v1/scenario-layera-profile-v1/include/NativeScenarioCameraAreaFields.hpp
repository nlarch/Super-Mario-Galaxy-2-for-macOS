#pragma once
#include "NativeScenarioCameraAreaProfile.hpp"
#include "Game/Util/JMapInfo.hpp"
#include <cstdint>
#include <cstring>
namespace NativeScenarioCameraAreaDetail {
struct OriginalRow {
 int row, tableCount, zone;
 const char* zoneName; const char* member;
 int values[15]; std::uint32_t floatBits[9];
};
inline constexpr const char* intKeys[] = {"l_id","Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","InterpolateIn","InterpolateOut","SW_APPEAR","SW_A","SW_B","SW_AWAKE","FollowId","AreaShapeNo","MapParts_ID","Obj_ID"}; 
inline constexpr const char* floatKeys[] = {"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"}; 
inline constexpr OriginalRow originals[] = {
 {0,4,0,"IslandFleetGalaxy","/jmp/placement/layera/cameracubeinfo",{1,70,-1,8000,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0xc6bdd800u,0xc5e74000u,0xc71d3a00u,0x43340000u,0x00000000u,0x43340000u,0x41000000u,0x40800000u,0x40e00000u}},
 {1,4,0,"IslandFleetGalaxy","/jmp/placement/layera/cameracubeinfo",{5,73,-1,8000,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0xc6bdd800u,0xc6322000u,0xc71ca400u,0x43340000u,0x00000000u,0x43340000u,0x41000000u,0x40800000u,0x40e00000u}},
 {2,4,0,"IslandFleetGalaxy","/jmp/placement/layera/cameracubeinfo",{6,74,-1,8001,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0xc6d93000u,0xc5e74000u,0xc71d3a00u,0x43340000u,0x00000000u,0x43340000u,0x41000000u,0x40800000u,0x40000000u}},
 {3,4,0,"IslandFleetGalaxy","/jmp/placement/layera/cameracubeinfo",{7,75,-1,8001,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0xc6d48000u,0xc6315800u,0xc71d0800u,0x43340000u,0x00000000u,0x43340000u,0x41000000u,0x40800000u,0x40400000u}},
 {0,3,6,"HoleSphere3Zone","/jmp/placement/layera/cameracubeinfo",{16,12,-1,13,-1,-1,-1,-1,-1,-1,-1,-1,3,-1,-1},{0xc3e10000u,0x43c2b7c2u,0x44c1c000u,0x00000000u,0x00000000u,0x00000000u,0x3f19999au,0x3f800000u,0x3f19999au}},
 {1,3,6,"HoleSphere3Zone","/jmp/placement/layera/cameracubeinfo",{14,11,-1,12,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0xc2b40000u,0xc4430000u,0x44250000u,0x42d8511bu,0x420e9040u,0xc29f4fa9u,0x3f000000u,0x3f000000u,0x3f333333u}},
 {2,3,6,"HoleSphere3Zone","/jmp/placement/layera/cameracubeinfo",{18,14,-1,15,-1,-1,-1,-1,-1,-1,-1,-1,3,-1,-1},{0xc4c4b1f8u,0xc39b8293u,0x4314699au,0x43340000u,0x00000000u,0x00000000u,0x3f266666u,0x3f99999au,0x3f266666u}},
 {0,1,9,"PetitPorterAZone","/jmp/placement/common/cameracubeinfo",{0,0,-1,1000,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0xc1b1586fu,0xc489f194u,0xc36621b9u,0x00000000u,0x00000000u,0x00000000u,0x40e3a04du,0x408f9f82u,0x40ef91e0u}},
 {0,2,3,"SorajimaBossZone","/jmp/placement/common/cameracubeinfo",{0,100,-1,50,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0xc3160000u,0xc5098000u,0x43160000u,0x00000000u,0x00000000u,0x00000000u,0x40a80000u,0x40a00000u,0x40ac0000u}},
 {1,2,3,"SorajimaBossZone","/jmp/placement/common/cameracubeinfo",{1,101,-1,51,-1,-1,-1,50,-1,-1,-1,-1,0,-1,-1},{0xc2cde20bu,0xc50224c7u,0x418b699au,0x00000000u,0x00000000u,0x00000000u,0x40980000u,0x40900000u,0x40980000u}},
 {0,1,5,"EasySmallPlanetZone","/jmp/placement/common/cameracubeinfo",{0,0,-1,1,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0x42f00000u,0xc5834000u,0xc2480000u,0x00000000u,0x00000000u,0x00000000u,0x41200000u,0x41200000u,0x41200000u}},
 {0,2,7,"CylinderPlanetZone","/jmp/placement/common/cameracubeinfo",{0,0,-1,1000,-1,-1,-1,-1,-1,-1,-1,-1,3,-1,-1},{0x00000000u,0x00000000u,0x45bb8000u,0xc2b40000u,0x00000000u,0x00000000u,0x40a00000u,0x41c80000u,0x40a00000u}},
 {1,2,7,"CylinderPlanetZone","/jmp/placement/common/cameracubeinfo",{1,1,-1,1001,-1,-1,-1,-1,-1,-1,-1,-1,0,-1,-1},{0xc43b8000u,0xc2480000u,0xc5480000u,0xbef6abdeu,0x39df58c1u,0x429a00e8u,0x3f800000u,0x3f800000u,0x3f800000u}},
};
inline int match(const JMapInfoIter& row, NativeOriginalStageComposition::ScenarioCameraAreaProfile& out) {
 out={};
 if(!row.isValid()||!row.mInfo||row.mInfo->getNumFields()!=26)return -1;
 const char* name=nullptr;const char* validity=nullptr;
 if(!row.getValue("name",&name)||!name||std::strcmp(name,"CameraArea")||
    !row.getValue("Validity",&validity)||!validity||std::strcmp(validity,"Valid"))return -1;
 // Required 26 original columns, source defaults only for truly absent columns.
 const char* absent[]={"Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7","Priority","SW_DEAD","SW_PARAM"};
 for(const auto* key:absent)if(row.mInfo->searchItemInfo(key)>=0)return -1;
 int values[15];std::uint32_t bits[9];
 for(unsigned i=0;i<15;++i)if(!row.getValue(intKeys[i],&values[i]))return -1;
 for(unsigned i=0;i<9;++i){float value=0;if(!row.getValue(floatKeys[i],&value))return -1;std::memcpy(&bits[i],&value,4);}
 for(unsigned i=0;i<13;++i){
  const auto& expected=originals[i];
  if(row.mIndex!=expected.row||row.mInfo->getNumEntries()!=expected.tableCount)continue;
  bool same=true;
  for(unsigned k=0;k<15;++k)if(values[k]!=expected.values[k])same=false;
  for(unsigned k=0;k<9;++k)if(bits[k]!=expected.floatBits[k])same=false;
  if(!same)continue;
  out.tupleIndex=i;out.expectedZone=expected.zone;out.expectedZoneName=expected.zoneName;out.expectedMember=expected.member;
  return static_cast<int>(i);
 }
 return -1;
}
inline bool arguments(const int* args) {
 if(!args)return false;
 for(unsigned i=4;i<8;++i)if(args[i]!=-1)return false;
 for(const auto& expected:originals){
  bool same=true;for(unsigned i=0;i<4;++i)if(args[i]!=expected.values[i+1])same=false;
  if(same)return true;
 }
 return false;
}
}
