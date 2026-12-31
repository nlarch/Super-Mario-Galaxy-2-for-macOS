# prologue-son (10 novembre) : sons et musiques du prologue (livre, ouverture, Luma, Bowser, Spin Driver), d'apres les donnees et le DOL G2.
# A brancher apres vaisseau-son (et apres tous les patchs du prologue : prologue-livre, prologue-demos, prologue-koopa, v1-livre...).
# Partie de Nicolas sur p4w (claude-run/partie-prologue-20261110-004602) : seule musique demarree STM_SMG2_EV_PROLOGUE_02 ; stubs
# « son ... non porte » dans OpeningDemoObj et StoryBookDemo ; TicoBaby::exeDemo vide ; colonne ActionSe des feuilles Sound ignoree.
# 1. TicoBaby::exeDemo (0x80367950) : pendant la demo ベビチコ出会い, hors livre occupe (0x80147640), premiere image (pas = mot 0x807E3108,
#    sbss2, lu comme 0 : suppose) de la partie マリオ驚き -> MR::startSubBGM("BGM_SMG2_EV_PROLO_03") ; pas 114 de チコ帽子の中へ ->
#    MR::startSubBGM("BGM_SMG2_JG_MEETCHIKO"). exeWait (0x803678C0) : startSoundInPlayerDistance(this, "Shining", 1000) : ligne
#    ActionSound TicoBaby/Shining (SE_OJ_LV_OP_D_TICO_SHINING) jouee si Mario est a moins de 1000 (approche : pas d'attenuation).
# 2. Feuilles Sound des demos : la colonne G2 ActionSe (hash 0xa1233748) donne un declencheur ActionSound de l'objet au nom de la demo
#    (MeetTicoBaby/MRVoiceGraceAtTico, MeetKoopa/WhiteOutScreen, MeetKoopa/MarioSurprised). Le DemoSoundKeeper du port (SMG1) ne lit
#    que Bgm et SystemSe : on joue ActionSe a la premiere image de la partie, comme SystemSe.
# 3. Lecteur ActionSound (AudG2Action) : StoryBook (tournage des pages, bck TurnPage*), TicoBaby (bck DemoMeetTicoBaby,
#    DemoRideSpinDriver), DemoKoopa (bck CastleAssault, DemoMeetKoopa), Peach, PeachShootingStar, et les objets de demo
#    MeetTicoBaby, MeetKoopa, RideSpinDriver.
# 4. Stubs remplaces : OpeningDemoObj etoile filante (PeachShootingStar/ShootingStar), bouton A (PeachLetterMini/SyTalkOk,
#    SE_SY_TALK_OK), lettre a l'image 100 (PeachLetterMini/Appear : SE_SV_PEACH_OPENING_LETTER, SE_SY_LETTER_APPEAR) ; StoryBookDemo
#    SelectOK (SE_SY_STORYBOOK_OK) et SelectNext (SE_SY_STORYBOOK_SELECT_YES). Les lettres sont des mises en page : sons systeme (suppose).
# Non portes : voix des dialogues (lignes DummyForMessage : paroles de Bowser, de Luma), vibrations, meteores (EffectEmitLoop).
# StageBgmInfo (ChangeBgmIdName) : PeachCastleGalaxy -> STM_SMG2_EV_PROLOGUE_05, lance seulement par EarthenPipe (Obj_arg4/5,
# 0x80297700) ou BgmChangeArea ; le tuyau du prologue a Obj_arg4 = -1 : pas de changement, conforme.
_TR = b'static const bool sV1SonTrace = std::getenv("PETARI_AUDIO_TRACE") != nullptr;\n'

PATCHES["AudG2Action"]["edits"] += [
    (b'"PetitPorter", "PowerStar"};',
     b'"PetitPorter", "PowerStar", "StoryBook", "TicoBaby", "DemoKoopa", "Peach", "PeachShootingStar",\n'
     b'                              "MeetTicoBaby", "MeetKoopa", "RideSpinDriver"};'),
    (b'bool AudG2ActionSound(const LiveActor* a, const char* trigger) {\n',
     b'// prologue-son : declencheur ActionSound d\'un objet de demo (ObjName = nom de la demo), joue en son systeme.\n'
     b'bool AudG2DemoSound(const char* demo, const char* trigger) {\n'
     b'    loadTables();\n'
     b'    auto it = sKeys.find(demo ? demo : "");\n'
     b'    if (it == sKeys.end() || !trigger || !*trigger) return false;\n'
     b'    bool hit = false;\n'
     b'    for (const Row& r : it->second.rows) if (r.tt == -1 && r.trigger == trigger) {\n'
     b'        std::fprintf(stderr, "[audio-prologue] demo %s %s : %s\\n", demo, trigger, r.label.c_str());\n'
     b'        if (r.st == 1) MR::startSystemLevelSE(r.label.c_str(), -1, -1); else MR::startSystemSE(r.label.c_str(), -1, -1);\n'
     b'        hit = true;\n'
     b'    }\n'
     b'    if (!hit) std::fprintf(stderr, "[audio-prologue] demo %s %s : aucune ligne ActionSound\\n", demo, trigger);\n'
     b'    return hit;\n'
     b'}\n'
     b'bool AudG2ActionSound(const LiveActor* a, const char* trigger) {\n'),
]

PATCHES["DemoExecutor"]["prefix"] = PATCHES["DemoExecutor"].get("prefix", b"") + (
    b'#include <map>\n#include <string>\n#include <utility>\n#include <vector>\n#include "Game/Util/JMapInfo.hpp"\n'
    b'bool AudG2DemoSound(const char*, const char*);\n')
PATCHES["DemoExecutor"]["edits"] += [
    (b'    mSoundKeeper = new DemoSoundKeeper(this);\n',
     b'    mSoundKeeper = new DemoSoundKeeper(this);\n'
     b'    {   // prologue-son : colonne ActionSe de la feuille Sound (G2), ignoree par DemoSoundKeeper.\n'
     b'        JMapInfo* map = nullptr;\n'
     b'        const s32 n = DemoFunction::createSheetParser(this, "Sound", &map);\n'
     b'        for (s32 i = 0; map && i < n; i++) {\n'
     b'            const char* part = nullptr; const char* se = nullptr;\n'
     b'            if (map->getValue(i, "PartName", &part) && map->getValue(i, "ActionSe", &se) && part && se && *se)\n'
     b'                v1ActionSe()[this].push_back(std::make_pair(std::string(part), std::string(se)));\n'
     b'        }\n'
     b'    }\n'),
    (b'            std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::update));\n',
     b'            std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::update));\n'
     b'            auto as = v1ActionSe().find(this);\n'
     b'            if (as != v1ActionSe().end()) for (const auto& ps : as->second)\n'
     b'                if (MR::isDemoPartFirstStep(ps.first.c_str())) AudG2DemoSound(mSheetName, ps.second.c_str());\n'),
    (b'DemoExecutor::DemoExecutor(const char* pName)\n',
     b'static std::map<const DemoExecutor*, std::vector<std::pair<std::string, std::string> > >& v1ActionSe() {\n'
     b'    static std::map<const DemoExecutor*, std::vector<std::pair<std::string, std::string> > > m;\n'
     b'    return m;\n'
     b'}\n'
     b'DemoExecutor::DemoExecutor(const char* pName)\n'),
]

PATCHES["TicoBaby"]["prefix"] = PATCHES["TicoBaby"].get("prefix", b"") + (
    b'#include <cstdlib>\n#include "Game/Demo/DemoFunction.hpp"\n#include "Game/Util/ActorMovementUtil.hpp"\n'
    b'class LiveActor;\nbool AudG2ActionSound(const LiveActor*, const char*);\nbool v1LivreOccupe();\n')
PATCHES["TicoBaby"]["edits"] += [
    (b'    // startSoundInPlayerDistance (son \xc2\xab Shining \xc2\xbb \xc3\xa0 moins de 1000) n\'existe pas dans le port : non port\xc3\xa9.\n',
     b'    // startSoundInPlayerDistance(this, "Shining", 1000) (0x80019D60) : ligne ActionSound Shining si Mario est a moins de 1000 (prologue-son).\n'
     b'    if (MR::calcDistanceToPlayer(this) < 1000.0f) AudG2ActionSound(this, "Shining");\n'),
    (b'    // Musiques de la d\xc3\xa9mo de rencontre : lot P4.\n',
     b'    // 0x80367950 (prologue-son) : musiques de la demo de rencontre.\n'
     b'    if (!MR::isDemoActive(cDemoMeetTicoBaby) || v1LivreOccupe()) return;\n'
     b'    static const char cSurprise[] = "\\203\\175\\203\\212\\203\\111\\213\\301\\202\\253";  // Mario odoroki\n'
     b'    static const char cChapeau[] = "\\203\\140\\203\\122\\226\\130\\216\\161\\202\\314\\222\\206\\202\\326";  // Tico boushi no naka he\n'
     b'    if (DemoFunction::isDemoPartActiveFunction(cSurprise) && DemoFunction::getDemoPartStepFunction(cSurprise) == 0) {\n'
     b'        std::fprintf(stderr, "[audio-prologue] musique BGM_SMG2_EV_PROLO_03 (Mario surpris)\\n");\n'
     b'        MR::startSubBGM("BGM_SMG2_EV_PROLO_03", false);\n'
     b'    }\n'
     b'    if (DemoFunction::isDemoPartActiveFunction(cChapeau) && DemoFunction::getDemoPartStepFunction(cChapeau) == 114) {\n'
     b'        std::fprintf(stderr, "[audio-prologue] musique BGM_SMG2_JG_MEETCHIKO (Luma dans la casquette)\\n");\n'
     b'        MR::startSubBGM("BGM_SMG2_JG_MEETCHIKO", false);\n'
     b'    }\n'),
]

PATCHES["OpeningDemoObj"]["prefix"] = PATCHES["OpeningDemoObj"].get("prefix", b"") + (
    b'#include "Game/Util/SoundUtil.hpp"\nclass LiveActor;\nbool AudG2ActionSound(const LiveActor*, const char*);\n')
PATCHES["OpeningDemoObj"]["edits"] += [
    (b'            std::fprintf(stderr, "[v1-ouverture] etoile filante %s (son ShootingStar non porte)\\n", action);\n',
     b'            const bool son = AudG2ActionSound(mEtoile, "ShootingStar");\n'
     b'            std::fprintf(stderr, "[audio-prologue] etoile filante %s : ShootingStar %s\\n", action, son ? "joue" : "sans ligne");\n'),
    (b'        std::fprintf(stderr, "[v1-ouverture] bouton A (son SyTalkOk non porte)\\n");\n',
     b'        MR::startSystemSE("SE_SY_TALK_OK", -1, -1);\n'
     b'        std::fprintf(stderr, "[audio-prologue] bouton A : SE_SY_TALK_OK\\n");\n'),
    (b'    if (MR::isStep(this, 100)) std::fprintf(stderr, "[v1-ouverture] lettre : son Appear non porte\\n");\n',
     b'    if (MR::isStep(this, 100)) {\n'
     b'        MR::startSystemSE("SE_SV_PEACH_OPENING_LETTER", -1, -1);\n'
     b'        MR::startSystemSE("SE_SY_LETTER_APPEAR", -1, -1);\n'
     b'        std::fprintf(stderr, "[audio-prologue] lettre : SE_SV_PEACH_OPENING_LETTER, SE_SY_LETTER_APPEAR\\n");\n'
     b'    }\n'),
]

PATCHES["StoryBookDemo"]["prefix"] = PATCHES["StoryBookDemo"].get("prefix", b"") + b'#include "Game/Util/SoundUtil.hpp"\n'
PATCHES["StoryBookDemo"]["edits"] += [
    (b'        std::fprintf(stderr, "[v1-livre] demo : A (son SelectOK non porte)\\n");\n',
     b'        MR::startSystemSE("SE_SY_STORYBOOK_OK", -1, -1);\n'
     b'        std::fprintf(stderr, "[audio-prologue] livre A : SE_SY_STORYBOOK_OK\\n");\n'),
    (b'            std::fprintf(stderr, "[v1-livre] demo : page suivante (son SelectNext non porte)\\n");\n',
     b'            MR::startSystemSE("SE_SY_STORYBOOK_SELECT_YES", -1, -1);\n'
     b'            std::fprintf(stderr, "[audio-prologue] livre page suivante : SE_SY_STORYBOOK_SELECT_YES\\n");\n'),
    (b'            std::fprintf(stderr, "[v1-livre] demo : texte valide (son SelectOK non porte)\\n");\n',
     b'            MR::startSystemSE("SE_SY_STORYBOOK_OK", -1, -1);\n'
     b'            std::fprintf(stderr, "[audio-prologue] livre texte valide : SE_SY_STORYBOOK_OK\\n");\n'),
]
