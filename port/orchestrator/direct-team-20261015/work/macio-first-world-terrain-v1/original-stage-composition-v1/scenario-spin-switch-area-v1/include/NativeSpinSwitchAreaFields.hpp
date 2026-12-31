#pragma once
#include "NativeStageSpinSwitchAreaBinding.hpp"
#include "NativeStageAreaBinding.hpp"
#include "Game/Util/JMapInfo.hpp"
#include <cstring>
#include <cstdint>
namespace NativeCompositionSpinSwitchArea::Detail {
inline NativeOriginalStageComposition::SpinSwitchAreaStatus inspectFields(const JMapInfoIter& row,NativeOriginalStageComposition::SpinSwitchAreaFields& out){
 using namespace NativeOriginalStageComposition;out={};
 if(!row.isValid()||!row.mInfo||row.mIndex!=1||row.mInfo->getNumEntries()!=10){out.failedField="original table/row";return SpinSwitchAreaStatus::UnsupportedFields;}
 const char* name=nullptr;if(!row.getValue("name",&name)||!name||std::strcmp(name,"SpinSwitchArea")){out.failedField="name";return SpinSwitchAreaStatus::WrongName;}
 if(!readAreaShape(row,out.rawForm,out.nativeForm)||out.rawForm!=0||out.nativeForm!=1){out.failedField="AreaShapeNo";return SpinSwitchAreaStatus::UnsupportedShape;}
 {int value=0;if(!row.getValue("l_id",&value)||value!=19){out.failedField="l_id";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_arg0",&value)||value!=-1){out.failedField="Obj_arg0";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_arg1",&value)||value!=-1){out.failedField="Obj_arg1";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_arg2",&value)||value!=-1){out.failedField="Obj_arg2";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_arg3",&value)||value!=-1){out.failedField="Obj_arg3";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_arg4",&value)||value!=-1){out.failedField="Obj_arg4";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_arg5",&value)||value!=-1){out.failedField="Obj_arg5";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_arg6",&value)||value!=-1){out.failedField="Obj_arg6";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_arg7",&value)||value!=-1){out.failedField="Obj_arg7";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Priority",&value)||value!=-1){out.failedField="Priority";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("SW_APPEAR",&value)||value!=-1){out.failedField="SW_APPEAR";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("SW_A",&value)||value!=7){out.failedField="SW_A";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("SW_B",&value)||value!=-1){out.failedField="SW_B";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("SW_AWAKE",&value)||value!=-1){out.failedField="SW_AWAKE";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("FollowId",&value)||value!=-1){out.failedField="FollowId";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("AreaShapeNo",&value)||value!=0){out.failedField="AreaShapeNo";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("CommonPath_ID",&value)||value!=-1){out.failedField="CommonPath_ID";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("ClippingGroupId",&value)||value!=-1){out.failedField="ClippingGroupId";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("GroupId",&value)||value!=-1){out.failedField="GroupId";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("DemoGroupId",&value)||value!=-1){out.failedField="DemoGroupId";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("MapParts_ID",&value)||value!=-1){out.failedField="MapParts_ID";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {int value=0;if(!row.getValue("Obj_ID",&value)||value!=-1){out.failedField="Obj_ID";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("pos_x",&value)){out.failedField="pos_x";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0xc6cb3deau){out.failedField="pos_x";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("pos_y",&value)){out.failedField="pos_y";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0xc6016643u){out.failedField="pos_y";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("pos_z",&value)){out.failedField="pos_z";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0xc71e454fu){out.failedField="pos_z";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("dir_x",&value)){out.failedField="dir_x";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0x360637bdu){out.failedField="dir_x";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("dir_y",&value)){out.failedField="dir_y";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0x4332f0aau){out.failedField="dir_y";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("dir_z",&value)){out.failedField="dir_z";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0xb60637bdu){out.failedField="dir_z";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("scale_x",&value)){out.failedField="scale_x";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0x41000000u){out.failedField="scale_x";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("scale_y",&value)){out.failedField="scale_y";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0x40800000u){out.failedField="scale_y";return SpinSwitchAreaStatus::UnsupportedFields;}}
 {float value=0;std::uint32_t bits=0;if(!row.getValue("scale_z",&value)){out.failedField="scale_z";return SpinSwitchAreaStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=0x40800000u){out.failedField="scale_z";return SpinSwitchAreaStatus::UnsupportedFields;}}
 out.tupleIndex=0;out.expectedZone=0;out.placementId=19;out.expectedMember="/jmp/placement/layera/areaobjinfo";out.switchA=7;return SpinSwitchAreaStatus::Qualified;
}
}
