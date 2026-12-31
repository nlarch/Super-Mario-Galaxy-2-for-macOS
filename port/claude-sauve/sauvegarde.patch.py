# V1 étape 3 : sauvegarde au format G2 (GameData.bin de 12 448 octets, gros-boutiste, 3 fichiers, comme le DOL).
# À exécuter depuis patches.py après v1-etape3.patch.py :
#   exec(open(str(BASE/"claude-sauve/sauvegarde.patch.py"),encoding="utf-8").read())
# Remplace les blocs G1 de la sauvegarde. Crochet de test : PETARI_V1_SAUVE (voir SauvegardeG2.cpp). Sources : claude-sauve/sauve/.
import struct as _st
_SG = BASE / "claude-sauve/sauve"
_D = (BASE / "orig/SB4E01/sys/main.dol").read_bytes()
_H = _st.unpack(">64I", _D[:0x100])
def _off(a):
    for i in range(18):
        if _H[18 + i] <= a < _H[18 + i] + _H[36 + i] and _H[i]: return _H[i] + a - _H[18 + i]
def _chaine(a):
    o = _off(a); return _D[o:_D.index(b"\0", o)]
def _u32(a): return _st.unpack(">I", _D[_off(a):_off(a) + 4])[0]
def _lit(b): return '"' + "".join("\\%03o" % c for c in b) + '"'
def galaxies_g2():
    import sys as _sys
    _sys.path.insert(0, str(_SG))
    import galaxies_g2 as _g
    return "const GalaxieNom cGalaxies[] = {\n" + "".join('    {"%s", %d},\n' % g for g in _g.table(str(BASE))) + "};\n"
_drap = [_chaine(_u32(0x8064DF48 + i * 4)) for i in range(59)]
_vals = [(_chaine(_u32(0x8064E078 + i * 8)), _u32(0x8064E07C + i * 8) >> 16) for i in range(36)]
_inc = "const char* const cDrapeaux[] = {\n" + "".join("    %s,\n" % _lit(n) for n in _drap) + "};\n"
_inc += "const ValeurG2 cValeurs[] = {\n" + "".join("    {%s, %d},\n" % (_lit(n), d) for n, d in _vals) + "};\n"
_inc += "const char* const cNomMorts = %s;\n" % _lit("累積死亡回数".encode("shift_jis"))
_inc += "const char* const cDrapeauOuverture = %s;\n" % _lit("オープニング実行".encode("shift_jis"))
_inc += "const char* const cDrapeauGameOver = %s;\n" % _lit("ゲームオーバーで終了".encode("shift_jis"))
# Galaxies du bloc GALA : noms de GalaxyDataTable triés, scénarios comptés dans chaque archive du disque d'origine.
_inc += galaxies_g2()
(_SG / "tables_g2.inc").write_text(_inc)
_rec = next(c for c in json.load(open(_SAVE / "COMPILE-COMMANDS-FOUR-TUS-v3.json")) if "GameDataHolder" in c["unit"])
json.dump({"argv": _rec["argv"], "cwd": _rec["cwd"]}, open(RUN / "compile-gamedataholder.json", "w"))
PATCHES["SauvegardeG2"] = {"source": _SG / "SauvegardeG2.cpp", "object": "SauvegardeG2.o", "recipe": "compile-savehandle.json",
                           "header": True, "add": True, "edits": []}
_INC = b'#include "%s/SauvegardeG2.hpp"\n' % str(_SG).encode()
_R = lambda a, b: (a, b)
PATCHES["GameDataHolder"] = {
    "source": _SAVE / "src/GameDataHolder.sjis.cpp", "object": "GameDataHolder.o", "recipe": "compile-gamedataholder.json", "header": True, "prefix": _INC,
    "edits": [
        (b'    mChunkHolder->addChunk(mPlayerStatus);\n    mChunkHolder->addChunk(mEventFlagChecker->getChunk());\n    mChunkHolder->addChunk(mStarPieceAlmsStorage);\n'
         b'    mChunkHolder->addChunk(mSpinDriverPathStorage);\n    mChunkHolder->addChunk(mEventValueChecker);\n    mChunkHolder->addChunk(mAllGalaxyStorage);\n',
         b'    SauvegardeG2::brancher(this, mChunkHolder);\n'),
        (b'snprintf(mName, sizeof(mName), "mario1");', b'snprintf(mName, sizeof(mName), "user1");'),
        (b'    return strstr(mName, "mario") != nullptr;\n', b'    return true;\n'),
        (b'    return mEventFlagChecker->canOn(pFlagName);\n', b'    if (SauvegardeG2::indiceDrapeau(pFlagName) >= 0) return true;\n    return mEventFlagChecker->canOn(pFlagName);\n'),
        (b'    return mEventFlagChecker->isOn(pFlagName);\n', b'    const int g2 = SauvegardeG2::indiceDrapeau(pFlagName);\n    if (g2 >= 0) return SauvegardeG2::drapeau(this, g2);\n    return mEventFlagChecker->isOn(pFlagName);\n'),
        (b'    mEventFlagChecker->tryOn(pFlagName);\n', b'    const int g2 = SauvegardeG2::indiceDrapeau(pFlagName);\n    if (g2 >= 0) { SauvegardeG2::poserDrapeau(this, g2, true); return; }\n    mEventFlagChecker->tryOn(pFlagName);\n'),
        (b'    u16 value = mEventValueChecker->getValue(pName);\n\n    return value;\n', b'    const int g2 = SauvegardeG2::indiceValeur(pName);\n    if (g2 >= 0) return SauvegardeG2::valeur(this, g2);\n    u16 value = mEventValueChecker->getValue(pName);\n\n    return value;\n'),
        (b'    mEventValueChecker->setValue(pName, value);\n', b'    const int g2 = SauvegardeG2::indiceValeur(pName);\n    if (g2 >= 0) { SauvegardeG2::poserValeur(this, g2, value); return; }\n    mEventValueChecker->setValue(pName, value);\n'),
        (b'    mStarPieceAlmsStorage->initializeData();\n}\n', b'    mStarPieceAlmsStorage->initializeData();\n    SauvegardeG2::reinitialiser(this);\n}\n'),
    ],
    "all": [(b'getGameEventValue("MissNum")', b'getGameEventValue(SauvegardeG2::nomMorts())'), (b'setGameEventValue("MissNum"', b'setGameEventValue(SauvegardeG2::nomMorts()')],
}
PATCHES["BinaryDataChunkHolder"] = {
    "source": _LEG / "src/Game/System/BinaryDataChunkHolder.cpp", "object": "BinaryDataChunkHolder.cpp.o", "recipe": "compile-liveactor.json", "header": True, "prefix": _INC,
    "edits": [(b'    pData[0] = 1;\n', b'    pData[0] = 2;\n'),
              (b'    pData->mSignature = pChunk->getSignature();\n    pData->mHash = pChunk->makeHeaderHashCode();\n    pData->mChunkSize = pChunk->serialize(pData->getData(), bufferSize - pData->getDataOffset()) + pData->getDataOffset();\n',
               b'    SauvegardeG2::ecrit32(&pData->mSignature, pChunk->getSignature());\n    SauvegardeG2::ecrit32(&pData->mHash, pChunk->makeHeaderHashCode());\n'
               b'    SauvegardeG2::ecrit32(&pData->mChunkSize, pChunk->serialize(pData->getData(), bufferSize - pData->getDataOffset()) + pData->getDataOffset());\n'),
              (b'findFromSignature(chunkData->mSignature)', b'findFromSignature(SauvegardeG2::lu32(&chunkData->mSignature))'),
              (b'chunkData->mHash != chunk->makeHeaderHashCode()', b'SauvegardeG2::lu32(&chunkData->mHash) != chunk->makeHeaderHashCode()')],
    "all": [(b'chunkData->mChunkSize', b'SauvegardeG2::lu32(&chunkData->mChunkSize)'),
            (b'reinterpret_cast< const BinaryDataChunkHolderChunkData* >(&pData[size])->mChunkSize', b'SauvegardeG2::lu32(&pData[size + 8])')],
}
PATCHES["SaveDataFileAccessor"] = {
    "source": _LEG / "src/Game/System/SaveDataFileAccessor.cpp", "object": "SaveDataFileAccessor.cpp.o", "recipe": "compile-liveactor.json", "header": True,
    "edits": [(b'strstr(pInfo[i].mName, "mario") != nullptr || strstr(pInfo[i].mName, "luigi") != nullptr', b'strstr(pInfo[i].mName, "user") != nullptr')],
}
PATCHES["SaveDataHandler"] = {
    "source": _LEG / "src/Game/System/SaveDataHandler.cpp", "object": "SaveDataHandler.cpp.o", "recipe": "compile-liveactor.json", "header": True, "prefix": _INC,
    "edits": [(b'{{"mario", 0xF80}, {"luigi", 0xF80}, {"config", 0x60}}', b'{{"user", 0xF80}, {"config", 0x60}}'),
              (b'    u32 offset = 0x140;\n', b'    u32 offset = 0x80;\n'),
              # Le DOL n'écrit que user1-3 / config1-3 : un autre numéro vient d'un écran de fichiers G1 (6 fichiers).
              (b'        fileAccessor.makeUserFileInfo(&userFileInfo, fileName);\n\n        if (userFileInfo.mKind == 0) {\n',
               b'        fileAccessor.makeUserFileInfo(&userFileInfo, fileName);\n'
               b'        if (userFileInfo.mData == nullptr) OSPanic(__FILE__, __LINE__, "GameData.bin G2 : pas de fichier %s (3 fichiers utilisateur)", fileName);\n\n'
               b'        if (userFileInfo.mKind == 0) {\n'),
              (b'    fileAccessor.makeUserFileInfo(&gameFileInfo, pUserFile->getGameDataName());\n',
               b'    fileAccessor.makeUserFileInfo(&gameFileInfo, pUserFile->getGameDataName());\n'
               b'    if (gameFileInfo.mData == nullptr) OSPanic(__FILE__, __LINE__, "GameData.bin G2 : pas de fichier %s (3 fichiers utilisateur)", pUserFile->getGameDataName());\n'),
              (b'pFile->mHeader.mVersion = 2;', b'pFile->mHeader.mVersion = 3;'),
              (b'pFile->mHeader.mUserFileInfoNum = 19;', b'pFile->mHeader.mUserFileInfoNum = 7;'),
              (b'    for (int i = 0; i < 6; i++) {\n', b'    for (int i = 0; i < 3; i++) {\n'),
              (b'    if (pFileHeader->mVersion != 2) {\n', b'    if (pFileHeader->mVersion != 3) {\n'),
              (b'pFileHeader->mFileSize >= 0x10000', b'pFileHeader->mFileSize >= 0x8000'),
              (b'return pFileHeader->mUserFileInfoNum < 24;', b'return pFileHeader->mUserFileInfoNum < 15;'),
              (b'    if (!isCorrectFileHeader(_14)) {\n        return false;\n    }\n\n    SaveDataFileHeader* pFileHeader = reinterpret_cast< SaveDataFileHeader* >(_14);\n\n'
               b'    if (_C != OSRoundUp32B(pFileHeader->mFileSize)) {\n        return false;\n    }\n\n'
               b'    if (pFileHeader->mCheckSum != MR::calcCheckSum(_14 + sizeof(u32), pFileHeader->mFileSize - sizeof(u32))) {\n        return false;\n    }\n\n',
               b'    const u32 taille = SauvegardeG2::lu32(_14 + 12);\n    if (taille >= 0x8000 || _C != OSRoundUp32B(taille)) {\n        return false;\n    }\n\n'
               b'    if (SauvegardeG2::lu32(_14) != SauvegardeG2::somme(_14 + sizeof(u32), taille - sizeof(u32))) {\n        return false;\n    }\n\n'
               b'    // L\'en-tete du fichier est gros-boutiste ; en memoire il est natif.\n    SaveDataFile* pDisque = reinterpret_cast< SaveDataFile* >(_14);\n'
               b'    pDisque->mHeader.mVersion = SauvegardeG2::lu32(_14 + 4);\n    pDisque->mHeader.mUserFileInfoNum = SauvegardeG2::lu32(_14 + 8);\n    pDisque->mHeader.mFileSize = taille;\n'
               b'    if (!isCorrectFileHeader(_14)) {\n        return false;\n    }\n'
               b'    for (u32 i = 0; i < pDisque->mHeader.mUserFileInfoNum; i++) {\n        pDisque->mInfo[i].mOffset = SauvegardeG2::lu32(&pDisque->mInfo[i].mOffset);\n    }\n\n'),
              (b'    fileAccessorB.getHeader()->mCheckSum = MR::calcCheckSum(_14 + sizeof(u32), reinterpret_cast< SaveDataFileHeader* >(_14)->mFileSize - sizeof(u32));\n\n'
               b'    SaveDataFileHeader* pHeader = fileAccessorB.getHeader();\n    mNANDRequestInfo->setWriteSeq(::cSaveFileName, _14, OSRoundUp32B(pHeader->mFileSize), 60, 0);\n',
               b'    SaveDataFile* pDisque = reinterpret_cast< SaveDataFile* >(_14);\n    const u32 taille = pDisque->mHeader.mFileSize, nb = pDisque->mHeader.mUserFileInfoNum;\n'
               b'    for (u32 i = 0; i < nb; i++) {\n        SauvegardeG2::ecrit32(&pDisque->mInfo[i].mOffset, pDisque->mInfo[i].mOffset);\n    }\n'
               b'    SauvegardeG2::ecrit32(_14 + 4, pDisque->mHeader.mVersion);\n    SauvegardeG2::ecrit32(_14 + 8, nb);\n    SauvegardeG2::ecrit32(_14 + 12, taille);\n'
               b'    SauvegardeG2::ecrit32(_14, SauvegardeG2::somme(_14 + sizeof(u32), taille - sizeof(u32)));\n'
               b'    mNANDRequestInfo->setWriteSeq(::cSaveFileName, _14, OSRoundUp32B(taille), 60, 0);\n')],
}
PATCHES["ConfigDataMisc"] = {
    "source": _LEG / "src/Game/System/ConfigDataMisc.cpp", "object": "ConfigDataMisc.cpp.o", "recipe": "compile-liveactor.json", "header": True, "prefix": _INC,
    "edits": [(b'    JSUMemoryOutputStream stream = JSUMemoryOutputStream(pBuffer, size);\n\n    u8 flag = mFlag;\n    stream.write(&flag, sizeof(flag));\n\n'
               b'    OSTime lastModified = mLastModified;\n    stream.write(&lastModified, sizeof(lastModified));\n\n    return stream.mPosition;\n',
               b'    SauvegardeG2::ecrit64(pBuffer, u64(mLastModified));\n    return 8;\n'),
              (b'    JSUMemoryInputStream stream = JSUMemoryInputStream(pBuffer, size);\n\n    u8 flag;\n    stream.read(&flag, sizeof(flag));\n    mFlag = flag;\n\n'
               b'    if (stream.getAvailable() == 0) {\n        mLastModified = 0;\n    } else {\n        OSTime lastModified;\n        stream.read(&lastModified, sizeof(lastModified));\n        mLastModified = lastModified;\n    }\n',
               b'    mLastModified = OSTime(SauvegardeG2::lu64(pBuffer));\n')],
}
_sc = (_LEG / "src/Game/System/SysConfigFile.cpp").read_bytes()
_a = _sc.index(b's32 SysConfigChunk::deserialize'); _b = _sc.index(b'void SysConfigChunk::initializeData')
_c = _sc.index(b'void SysConfigChunk::initHeaderSerializer'); _d = _sc.index(b'SysConfigFile::SysConfigFile')
_e = _sc.index(b's32 SysConfigChunk::serialize')
PATCHES["SysConfigFile"] = {
    "source": _LEG / "src/Game/System/SysConfigFile.cpp", "object": "SysConfigFile.cpp.o", "recipe": "compile-liveactor.json", "header": True, "prefix": _INC,
    "edits": [(_sc[_a:_b], b'''namespace {
    // Champs G2 du bloc SYSC : tout est conserve a l'octet ; le temps annonce G1 n'existe pas dans le fichier.
    struct { u8 pal60; u16 banque, banqueMax; u8 vies; u16 hachage; } gSysG2;
    const struct { const char* nom; u16 o; } cSys[] = {{"mIsEncouragePal60", 0}, {"mTimeSent", 1}, {"mSentBytes", 9}, {"mBankStarPieceNum", 13},
                                                      {"mBankStarPieceMax", 15}, {"mGiftedPlayerLeft", 17}, {"mGiftedFileNameHash", 18}};
    const u8* champSys(const u8* p, const char* nom) {
        for (u32 i = 0, n = SauvegardeG2::lu16(p); i < n; i++)
            if (SauvegardeG2::lu16(p + 4 + i * 4) == u16(MR::getHashCode(nom))) return p + 4 + n * 4 + SauvegardeG2::lu16(p + 6 + i * 4);
        return nullptr;
    }
}
s32 SysConfigChunk::deserialize(const u8* pBuffer, u32 size) {
    const u8* q;
    gSysG2.pal60 = (q = champSys(pBuffer, "mIsEncouragePal60")) ? *q : 0;
    mTimeSent = (q = champSys(pBuffer, "mTimeSent")) ? OSTime(SauvegardeG2::lu64(q)) : 0;
    mSentBytes = (q = champSys(pBuffer, "mSentBytes")) ? SauvegardeG2::lu32(q) : 0;
    gSysG2.banque = (q = champSys(pBuffer, "mBankStarPieceNum")) ? SauvegardeG2::lu16(q) : 0;
    gSysG2.banqueMax = (q = champSys(pBuffer, "mBankStarPieceMax")) ? SauvegardeG2::lu16(q) : 0;
    gSysG2.vies = (q = champSys(pBuffer, "mGiftedPlayerLeft")) ? *q : 0;
    gSysG2.hachage = (q = champSys(pBuffer, "mGiftedFileNameHash")) ? SauvegardeG2::lu16(q) : 1;
    return 4 + SauvegardeG2::lu16(pBuffer) * 4 + SauvegardeG2::lu16(pBuffer + 2) <= size ? 0 : 3;
}

'''),
              (_sc[_c:_d], b'void SysConfigChunk::initHeaderSerializer() {\n}\n\n'),
              (b'u32 SysConfigChunk::makeHeaderHashCode() const {\n    return 0x1;\n', b'u32 SysConfigChunk::makeHeaderHashCode() const {\n    return 0x3;\n'),
              (_sc[_e:], b'''s32 SysConfigChunk::serialize(u8* pBuffer, u32 size) const {
    const int n = sizeof(cSys) / sizeof(cSys[0]);
    SauvegardeG2::ecrit16(pBuffer, n);
    SauvegardeG2::ecrit16(pBuffer + 2, 20);
    for (int i = 0; i < n; i++) {
        SauvegardeG2::ecrit16(pBuffer + 4 + i * 4, u16(MR::getHashCode(cSys[i].nom)));
        SauvegardeG2::ecrit16(pBuffer + 6 + i * 4, cSys[i].o);
    }
    u8* d = pBuffer + 4 + n * 4;
    d[0] = gSysG2.pal60;
    SauvegardeG2::ecrit64(d + 1, u64(mTimeSent));
    SauvegardeG2::ecrit32(d + 9, mSentBytes);
    SauvegardeG2::ecrit16(d + 13, gSysG2.banque);
    SauvegardeG2::ecrit16(d + 15, gSysG2.banqueMax);
    d[17] = gSysG2.vies;
    SauvegardeG2::ecrit16(d + 18, gSysG2.hachage);
    return 4 + n * 4 + 20;
}
''')],
}
PATCHES["SysConfigFile"]["prefix"] += b'#include "Game/Util/HashUtil.hpp"\n'
PATCHES["SaveDataHandleSequence"]["prefix"] = _INC + PATCHES["SaveDataHandleSequence"].get("prefix", b"")
PATCHES["SaveDataHandleSequence"]["edits"] += [
    (b'isPlayerMario ? "mario" : "luigi", index);', b'"user", index);'),
    (b'void SaveDataHandleSequence::update() {\n    updateNerve();\n', b'void SaveDataHandleSequence::update() {\n    updateNerve();\n    SauvegardeG2::testerSequence(this);\n'),
]
