#pragma once
class JMapInfo;
namespace NativeKuriboInteraction::Detail {
struct CueDefinition {const char* trigger=nullptr;const char* label=nullptr;int row=-1,triggerType=-1,type=-1;};
extern const CueDefinition definitions[11];
bool validateCues(const JMapInfo&);
}
