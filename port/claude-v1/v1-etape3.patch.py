# V1 étape 3 : sous PETARI_V1=1, la sauvegarde accepte les UserFile de l'écran de fichiers.
# À exécuter depuis patches.py, après v1-etape2.patch.py, juste avant `def main():`.
# La garde « Dreamer save boundary » n'admet que les deux fichiers courants du niveau ; FileSelector en a d'autres.
_SAVE = COMP / "scenario-dreamer-dead-count-area-v1/counter-storage-v2"
_recette = next(c for c in json.load(open(_SAVE / "COMPILE-COMMANDS-FOUR-TUS-v3.json")) if "SaveDataHandleSequence" in c["unit"])
json.dump({"argv": _recette["argv"], "cwd": _recette["cwd"]}, open(RUN / "compile-savehandle.json", "w"))
PATCHES["SaveDataHandleSequence"] = {
    "source": _SAVE / "src/SaveDataHandleSequence-authority-v3.sjis.cpp",
    "object": "SaveDataHandleSequence.o",
    "recipe": "compile-savehandle.json",
    "header": True,
    "edits": [(b'    if (!NativeOriginalStageComposition::requested()) return;\n'
               b'    const auto* system=SingletonHolder<GameSystem>::get();\n'
               b'    if (!system || !system->mSequenceDirector || system->mSequenceDirector->mSaveDataHandleSequence!=&sequence)\n',
               b'    if (std::getenv("PETARI_V1")) return;\n'
               b'    if (!NativeOriginalStageComposition::requested()) return;\n'
               b'    const auto* system=SingletonHolder<GameSystem>::get();\n'
               b'    if (!system || !system->mSequenceDirector || system->mSequenceDirector->mSaveDataHandleSequence!=&sequence)\n')],
}
_recette = next(c for c in json.load(open(_SAVE / "COMPILE-COMMANDS-FOUR-TUS-v3.json")) if "UserFile" in c["unit"])
json.dump({"argv": _recette["argv"], "cwd": _recette["cwd"]}, open(RUN / "compile-userfile.json", "w"))
_uf = (_SAVE / "src/UserFile-authority-v3.sjis.cpp").read_bytes()
_debut = _uf.index(b"requireDreamerFileBoundary(")
_corps = _uf.index(b"{", _debut) + 1
PATCHES["UserFile"] = {
    "source": _SAVE / "src/UserFile-authority-v3.sjis.cpp",
    "object": "UserFile.o",
    "recipe": "compile-userfile.json",
    "header": True,
    "edits": [(_uf[_debut:_corps], _uf[_debut:_corps] + b'\n    if (std::getenv("PETARI_V1")) return;')],
}
# Le lien de référence utilise counter-storage-v4 pour cette unité.
_SAVE4 = COMP / "scenario-dreamer-dead-count-area-v1/counter-storage-v4"
_recette = json.load(open(_SAVE4 / "COMPILE-COMMAND-v4.json"))
json.dump({"argv": _recette["argv"], "cwd": _recette["cwd"]}, open(RUN / "compile-galaxystorage.json", "w"))
_ENCORE = b'    if (NativeMarioFixture::enabled())\n'
_SAUF = b'    if (NativeMarioFixture::enabled() && !std::getenv("PETARI_V1"))\n'
PATCHES["GameDataGalaxyStorage"] = {
    "source": _SAVE4 / "src/GameDataGalaxyStorage.sjis.cpp",
    "object": "GameDataGalaxyStorage.o",
    "recipe": "compile-galaxystorage.json",
    "header": True,
    "edits": [(b'    dreamerActualStorage(holder,false).requireExportable();\n',
               b'    if (std::getenv("PETARI_V1")) return;\n    dreamerActualStorage(holder,false).requireExportable();\n'),
              (b'    (void)dreamerActualStorage(holder,false);\n',
               b'    if (std::getenv("PETARI_V1")) return;\n    (void)dreamerActualStorage(holder,false);\n'),
              (b'    s32 deserialize(const u8*,u32) override {\n',
               b'    s32 deserialize(const u8* d,u32 n) override {\n        if (std::getenv("PETARI_V1")) return GameDataAllGalaxyStorage::deserialize(d,n);\n'),
              (_ENCORE + b'        OSPanic(__FILE__,__LINE__,"native G2 HUD fresh-save profile refuses legacy galaxy import without G2 flags");\n',
               _SAUF + b'        OSPanic(__FILE__,__LINE__,"native G2 HUD fresh-save profile refuses legacy galaxy import without G2 flags");\n'),
              (_ENCORE + b'        OSPanic(__FILE__,__LINE__,"native G2 HUD fresh-save profile refuses legacy galaxy import before header read");\n',
               _SAUF + b'        OSPanic(__FILE__,__LINE__,"native G2 HUD fresh-save profile refuses legacy galaxy import before header read");\n')],
}
# La galaxie finale cherchée ici est un nom de G1, absent des données G2 : aucun fichier V1 n'est « complet ».
PATCHES["UserFile"]["edits"].append((
    b'bool UserFile::isPowerStarGetFinalChallengeGalaxy() const {\n',
    b'bool UserFile::isPowerStarGetFinalChallengeGalaxy() const {\n    if (std::getenv("PETARI_V1")) return false;\n'))
# Date et heure de l'écran de fichiers : format vu dans Dolphin (MM/JJ/AAAA HH:MM). Les balises MSBT du groupe 6 ne sont pas portées.
_MSG = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/message-lms-v14"
_cmds = json.load(open(_MSG / "v2/commands.json"))
json.dump({"argv": _cmds["commands"][12], "cwd": _cmds["cwd"]}, open(RUN / "compile-stringutil.json", "w"))
PATCHES["StringUtil"] = {
    "source": _MSG / "StringUtil.sjis.cpp",
    "object": "StringUtil.o",
    "recipe": "compile-stringutil.json",
    "prefix": b"#include <cstdio>\n#include <cstdlib>\n",
    "edits": [(b'    void makeDateString(PetariChar16* pDst, s32 size, s32 year, s32 month, s32 day) {\n',
               b'    void makeDateString(PetariChar16* pDst, s32 size, s32 year, s32 month, s32 day) {\n'
               b'        if (std::getenv("PETARI_V1")) { char t[16]; std::snprintf(t, sizeof(t), "%02d/%02d/%04d", int(month), int(day), int(year)); s32 i = 0; for (; t[i] && i < size - 1; ++i) pDst[i] = PetariChar16(t[i]); pDst[i] = 0; return; }\n'),
              (b'    void makeTimeString(PetariChar16* pDst, s32 size, s32 hour, s32 minute) {\n',
               b'    void makeTimeString(PetariChar16* pDst, s32 size, s32 hour, s32 minute) {\n'
               b'        if (std::getenv("PETARI_V1")) { char t[8]; std::snprintf(t, sizeof(t), "%02d:%02d", int(hour), int(minute)); s32 i = 0; for (; t[i] && i < size - 1; ++i) pDst[i] = PetariChar16(t[i]); pDst[i] = 0; return; }\n')],
}
# Le tableau d'événements G1 cite des galaxies absentes de G2 : accesseur vide, réponse « pas d'étoile ».
PATCHES["GameDataGalaxyStorage"]["edits"] += [
    (b'    return GameDataSomeScenarioAccessor(mSomeGalaxyStorages[findIndex(pGalaxyName)], scenarioNum);\n',
     b'    if (std::getenv("PETARI_V1") && findIndex(pGalaxyName) < 0) return GameDataSomeScenarioAccessor(nullptr, scenarioNum);\n'
     b'    return GameDataSomeScenarioAccessor(mSomeGalaxyStorages[findIndex(pGalaxyName)], scenarioNum);\n'),
    (b'    return mSomeGalaxyStorage->hasPowerStar(mScenarioNum - 1);\n',
     b'    if (mSomeGalaxyStorage == nullptr) return false;\n'
     b'    return mSomeGalaxyStorage->hasPowerStar(mScenarioNum - 1);\n'),
]
