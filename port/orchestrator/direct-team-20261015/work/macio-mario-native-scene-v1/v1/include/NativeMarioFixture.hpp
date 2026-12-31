#pragma once
class Scene;
class MarioActor;
class JKRArchive;
class GameSystemSceneController;
namespace NativeMarioFixture {
bool enabled();
void prepareMetadata();
void requestAfterStationed(GameSystemSceneController*);
void startWhenReady(GameSystemSceneController*);
Scene* createScene(const char* sceneName);
JKRArchive* receiveStageMap(const char* zoneName);
void noteActor(const char* event, const MarioActor*);
}
