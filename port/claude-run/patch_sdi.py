#!/usr/bin/python3
"""Crée la copie de travail de SceneDataInitializer avec le mode diagnostic.

Le mode ne s'active qu'avec PETARI_DIAG_PLACEMENT. Sans cette variable, le
comportement reste celui de la V111. Il ne vaut jamais preuve de fidélité.
"""
import pathlib
import sys

SOURCE, TARGET = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
data = SOURCE.read_bytes()

EDITS = [
    (b"void SceneDataInitializer::startStageFileLoad() {",
     b"#include <cstdlib>\n"
     b"static bool diagPlacement(){static const bool on=std::getenv(\"PETARI_DIAG_PLACEMENT\")!=nullptr;return on;}\n"
     b"#include <cstdarg>\n#include <cstdio>\n"
     b"static void diagGuard(const char* file,int line,const char* format,...){\n"
     b" char text[400];va_list args;va_start(args,format);std::vsnprintf(text,sizeof(text),format,args);va_end(args);\n"
     b" if(!diagPlacement())(OSPanic)(file,line,\"%s\",text);\n"
     b" static unsigned short seen[4096];const unsigned slot=static_cast<unsigned>(line)%4096u;\n"
     b" if(seen[slot]<3){++seen[slot];OSReport(\"[diag-guard] line=%d %s\\n\",line,text);}\n"
     b"}\n#define OSPanic diagGuard\n"
     b"void SceneDataInitializer::startStageFileLoad() {"),
    (b"            if(!std::strcmp(set->mName,\"PlantA\")) {\n"
     b"                if(phase!=Queue::CommonNormal||f.zone!=6",
     b"            if(diagPlacement()) {\n"
     b"                OSReport(\"[diag-row] queue=%u zone=%d table=%s row=%d l_id=%d name=%s shape=%d creator=%p\\n\",\n"
     b"                    unsigned(phase),f.zone,f.tableName,f.row,f.placementId,set->mName,set->mShapeId,\n"
     b"                    reinterpret_cast<const void*>(NameObjFactory::getCreator(set->mName)));\n"
     b"                continue;\n"
     b"            }\n"
     b"            if(!std::strcmp(set->mName,\"PlantA\")) {\n"
     b"                if(phase!=Queue::CommonNormal||f.zone!=6"),
    (b"    if(context.scenarioTakoboDataOnly||!scenarioTakoboPendingSet(true)||!scenarioOtherDataCountsComplete()) {",
     b"    if(diagPlacement()){context.scenarioTakoboDataOnly=true;return true;}\n"
     b"    if(context.scenarioTakoboDataOnly||!scenarioTakoboPendingSet(true)||!scenarioOtherDataCountsComplete()) {"),
    (b"void requireScenarioTakoboBoundEffects(){\n",
     b"void requireScenarioTakoboBoundEffects(){\n if(diagPlacement())return;\n"),
    (b"void requireSourceScenarioTakoboDataOnlyPhase(const SceneDataInitializer& owner,unsigned long long generation){\n",
     b"void requireSourceScenarioTakoboDataOnlyPhase(const SceneDataInitializer& owner,unsigned long long generation){\n"
     b" if(diagPlacement())return;\n"),
    (b"void bindSourceScenarioTakoboSceneToken(SceneDataInitializer& owner,unsigned long long generation,"
     b"const NativeSceneMessages::SceneToken& actualToken){\n",
     b"void bindSourceScenarioTakoboSceneToken(SceneDataInitializer& owner,unsigned long long generation,"
     b"const NativeSceneMessages::SceneToken& actualToken){\n"
     b" if(diagPlacement()){\n"
     b"  auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken queried;\n"
     b"  if(objects&&objects->mMessageHolder&&NativeSceneMessages::sceneToken(*objects->mMessageHolder,queried)==NativeSceneMessages::Status::Ok)context.pipeMessages=queried;\n"
     b"  context.scenarioTakoboDataOnly=false;context.state=Status::ScenarioAdmitted;\n"
     b"  OSReport(\"[diag-admit] scenario admitted without whitelist\\n\");\n"
     b"  return;\n"
     b" }\n"),
]

for old, new in EDITS:
    count = data.count(old)
    if count != 1:
        sys.exit(f"ancre trouvée {count} fois : {old[:60]!r}")
    data = data.replace(old, new)
data = data.replace(b"std::abort();", b"if(!diagPlacement())std::abort();")
TARGET.parent.mkdir(parents=True, exist_ok=True)
TARGET.write_bytes(data)
print("patch applique", len(EDITS))
