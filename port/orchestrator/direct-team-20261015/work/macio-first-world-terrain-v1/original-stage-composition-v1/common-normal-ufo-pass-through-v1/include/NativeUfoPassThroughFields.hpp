#pragma once
#include "NativeStageUfoPassThroughBinding.hpp"
#include "Game/Util/JMapInfo.hpp"
#include <cstring>
#include <cstdint>
namespace NativeCompositionUfo::Detail {
inline constexpr const char* model="UFOShapePassThroughPlanetParts";
inline bool attachValidated(const unsigned char* bytes,int size,int rows,JMapInfo& table){
 if(!bytes||size<16)return false;
 auto u32=[](const unsigned char* p){return (unsigned(p[0])<<24)|(unsigned(p[1])<<16)|(unsigned(p[2])<<8)|unsigned(p[3]);};
 auto u16=[](const unsigned char* p){return (unsigned(p[0])<<8)|unsigned(p[1]);};
 const unsigned count=u32(bytes),fields=u32(bytes+4),offset=u32(bytes+8),stride=u32(bytes+12);
 if(count!=unsigned(rows)||!fields||fields>64||offset<16+fields*12||offset>unsigned(size)||!stride||std::uint64_t(offset)+std::uint64_t(count)*stride>unsigned(size))return false;
 const unsigned strings=offset+count*stride;
 for(unsigned f=0;f<fields;++f){
  auto* field=bytes+16+f*12;unsigned off=u16(field+8),type=field[11],width=type==1?32:(type==4?2:(type==5?1:4));
  if(type>6||off+width>stride)return false;
  if(type==6)for(unsigned r=0;r<count;++r){unsigned pos=u32(bytes+offset+r*stride+off);if(pos>=unsigned(size)-strings||!std::memchr(bytes+strings+pos,0,unsigned(size)-strings-pos))return false;}
  if(type==1)for(unsigned r=0;r<count;++r)if(!std::memchr(bytes+offset+r*stride+off,0,32))return false;
 }
 return table.attach(bytes);
}
inline bool productTable(const JMapInfo& table){
 if(table.getNumEntries()!=406||table.getNumFields()!=2||table.mData->mEntrySize!=8||table.mData->mDataOffset!=40||table.getValueType("ModelName")!=6||table.getValueType("ClassName")!=6)return false;
 unsigned found=0;
 for(int i=0;i<406;++i){const char* name=nullptr;const char* kind=nullptr;
  if(!table.getValue(i,"ModelName",&name)||!table.getValue(i,"ClassName",&kind)||!name||!kind)return false;
  if(!std::strcmp(name,model)){if(i!=361||std::strcmp(kind,"SimpleMapObj"))return false;++found;}
 }
 return found==1;
}
inline bool emptyActionTable(const JMapInfo& table){
 if(table.getNumEntries()!=6380||table.getNumFields()!=19||table.mData->mEntrySize!=60||table.mData->mDataOffset!=244||table.getValueType("ObjName")!=6||table.getValueType("TriggerName")!=6)return false;
 for(int i=0;i<table.getNumEntries();++i){const char* name=nullptr;const char* trigger=nullptr;
  if(!table.getValue(i,"ObjName",&name)||!table.getValue(i,"TriggerName",&trigger)||!name||!trigger||!std::strcmp(name,model))return false;
 }
 return true;
}
inline NativeOriginalStageComposition::UfoPassThroughStatus inspectFields(int zone,const JMapInfoIter& row,NativeOriginalStageComposition::UfoPassThroughFields& out){
 using namespace NativeOriginalStageComposition;
 out={};out.expectedZone=6;out.expectedMember="/jmp/placement/common/objinfo";
 const char* name=nullptr;
 if(!row.isValid()||!row.getValue("name",&name)||!name||std::strcmp(name,model))return UfoPassThroughStatus::WrongName;
 if(zone!=6||row.mIndex!=25){out.failedField="source zone6 tuple25";return UfoPassThroughStatus::UnsupportedFields;}
 const char* intKeys[]={"l_id","Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7","SW_APPEAR","SW_DEAD","SW_A","SW_B","SW_AWAKE","SW_PARAM","MessageId","CameraSetId","ViewGroupId","CommonPath_ID","ShapeModelNo","MapParts_ID","Obj_ID","ClippingGroupId","GroupId","CastId","DemoGroupId"};const int intValues[]={187,-1,-1,-1,-1,-1,-1,-1,-1,13,-1,-1,-1,-1,-1,-1,-1,101,-1,-1,-1,-1,-1,-1,-1,-1};
 for(unsigned i=0;i<sizeof(intValues)/sizeof(*intValues);++i){int value=0;if(!row.getValue(intKeys[i],&value)||value!=intValues[i]){out.failedField=intKeys[i];return UfoPassThroughStatus::UnsupportedFields;}}
 const char* floatKeys[]={"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z","ParamScale"};const unsigned expected[]={0x00000000u,0x44a7dbdcu,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x3f800000u,0x3f800000u,0x3f800000u};
 for(unsigned i=0;i<10;++i){float value=0;unsigned bits=0;if(!row.getValue(floatKeys[i],&value)){out.failedField=floatKeys[i];return UfoPassThroughStatus::UnsupportedFields;}std::memcpy(&bits,&value,4);if(bits!=expected[i]){out.failedField=floatKeys[i];return UfoPassThroughStatus::UnsupportedFields;}}
 out.tupleIndex=0;out.placementId=187;out.expectedArchive=model;return UfoPassThroughStatus::Qualified;
}
}
