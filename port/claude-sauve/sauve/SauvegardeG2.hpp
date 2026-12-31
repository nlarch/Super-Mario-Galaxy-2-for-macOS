#pragma once
// Sauvegarde au format de Super Mario Galaxy 2 : blocs de GameData.bin écrits en gros-boutiste, comme sur Wii.
#include <revolution/types.h>
class BinaryDataChunkHolder;
class GameDataAllGalaxyStorage;
class GameDataHolder;
class GameDataPlayerStatus;
class SaveDataHandleSequence;
namespace SauvegardeG2 {
u16 lu16(const void*);
u32 lu32(const void*);
u64 lu64(const void*);
void ecrit16(void*, u16);
void ecrit32(void*, u32);
void ecrit64(void*, u64);
u32 somme(const u8*, u32);
void brancher(GameDataHolder*, BinaryDataChunkHolder*);
void reinitialiser(GameDataHolder*);
int indiceDrapeau(const char*);
bool drapeau(const GameDataHolder*, int);
void poserDrapeau(GameDataHolder*, int, bool);
int indiceValeur(const char*);
u16 valeur(const GameDataHolder*, int);
void poserValeur(GameDataHolder*, int, u16);
const char* nomMorts();
void testerSequence(SaveDataHandleSequence*);
}
