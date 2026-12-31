#pragma once
class JMapInfo;
namespace NativeKuriboPickups::Detail {
enum class CueStatus { Matched,MissingField,WrongRow,WrongLabel,UnsupportedParameters,NotUnique };
struct CueRow { const char* label=nullptr;int type=-1; };
CueStatus readActionCue(const JMapInfo&,const char* object,const char* trigger,int index,int type,const char* label,CueRow&);
}
