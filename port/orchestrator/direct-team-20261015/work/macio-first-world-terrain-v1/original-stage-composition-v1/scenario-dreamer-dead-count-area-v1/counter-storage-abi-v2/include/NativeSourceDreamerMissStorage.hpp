#pragma once
class GameDataHolder;
class GameDataAllGalaxyStorage;
namespace NativeOriginalStageComposition {
// Scene authority supplied by the real current SDI Context; no durable data lives there.
void requireSourceDreamerMissScene();
// Real file-owned allocation, called only from the genuine GameDataHolder constructor.
GameDataAllGalaxyStorage* createSourceDreamerGalaxyStorage(const GameDataHolder&);
// Read-only preflight before caller/global-miss mutations; keys must be ACTUAL current keys.
void requireSourceDreamerScenarioMissStorage(const char* stage, int scenario);
// Source scenario increment only after the genuine Dreamer volume query succeeds.
void incrementSourceDreamerScenarioMiss(const char* stage, int scenario);
// Save-lifecycle checks never require an active scene lease.
void requireSourceDreamerMissExportable(const GameDataHolder&);
void requireSourceDreamerMissImportSupported(const GameDataHolder&);
}
