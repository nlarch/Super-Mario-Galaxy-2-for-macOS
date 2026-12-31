# Fin de démo en attente du livre (DOL G2). A charger après prologue-koopa.patch.py (v1LivreOccupe de StoryBookDemo-p4b).
#
# Vu dans le DOL (Ghidra, 9 novembre 2026) :
#  - 0x80137A70 (fin du gardien de temps) : si la dernière partie de la feuille Time porte une action de texte du livre
#    (0x80134AF0 : types 0x10, 0x11, 0x13 = 16, 17, 19), la démo n'est PAS finie : l'exécuteur se suspend, appelle le livre
#    (0x80147390) et pose son drapeau +0x3CD ; sinon fin normale (0x80137B80).
#  - 0x80137860, drapeau +0x3CD posé : la démo finit (0x80137B80) quand le livre est en fin d'action de tournage
#    (0x801476E0) ; en attendant, la démo reste active et en pause, et le texte du livre (nerfs N8, N9, N11) attend A.
# Port : DemoExecutor::movement garde la démo active et en pause à la fin de son temps ; elle finit quand le livre, après
# avoir été occupé (v1LivreOccupe, 0x80147640 : fermeture vers une page, tournage), redevient libre.
# Approximation (supposé) : « fin du tournage » = livre de nouveau libre, pas le test d'image de 0x801476E0 ; 0x80147390 non
# porté (le texte du port attend déjà A quand la démo est en pause).
# Effet attendu : la rencontre de Tico se termine par la page tournée ; le livre revient en attente (N0) et les zones
# StoryBookAreaWarp de la page 2 marchent de nouveau.

PATCHES["DemoExecutor"]["prefix"] += (
    b"#include <cstdio>\n#include <cstdlib>\n#include \"Game/Demo/DemoActionKeeper.hpp\"\n#include \"Game/Util/StringUtil.hpp\"\nbool v1LivreOccupe();\nclass V1StoryBookText; V1StoryBookText* getV1StoryBookText(); void v1StoryBookTextMouvement(V1StoryBookText*);\n"
    b"namespace { struct V1AttenteLivre { const void* e; int etat; }; V1AttenteLivre gV1Attente[8]; }\n")
PATCHES["DemoExecutor"]["edits"].append((
    b"    if (mTimeKeeper->isDemoEnd()) {\n        end();\n",
    b"    if (mTimeKeeper->isDemoEnd()) {\n"
    b"        V1AttenteLivre* v1a = nullptr;\n"
    b"        for (V1AttenteLivre& a : gV1Attente) if (a.e == this) { v1a = &a; break; }\n"
    b"        if (v1a == nullptr && std::getenv(\"PETARI_V1\") && mActionKeeper != nullptr && mTimeKeeper->mNumPartInfos > 0) {\n"
    b"            const char* der = mTimeKeeper->mMainPartInfos[mTimeKeeper->mNumPartInfos - 1].mPartName;\n"
    b"            bool texte = false;\n"
    b"            for (s32 i = 0; i < mActionKeeper->mNumInfos; i++) {\n"
    b"                const DemoActionInfo* inf = mActionKeeper->mInfoArray[i];\n"
    b"                if (der != nullptr && inf->mPartName != nullptr && MR::isEqualString(inf->mPartName, der)\n"
    b"                    && (inf->mActionType == 16 || inf->mActionType == 17 || inf->mActionType == 19)) texte = true;\n"
    b"            }\n"
    b"            if (texte) for (V1AttenteLivre& a : gV1Attente) if (a.e == nullptr) {\n"
    b"                a.e = this; a.etat = 1; v1a = &a; mTimeKeeper->mIsPaused = true;\n"
    b"                if (V1StoryBookText* t = getV1StoryBookText()) v1StoryBookTextMouvement(t);  // 0x80147390 : requestMovementOn du texte\n"
    b"                std::fprintf(stderr, \"[v1-attente] %s : fin du temps, derniere partie %s avec texte du livre : demo en pause, attente du livre (0x80137A70)\\n\", mSheetName, der);\n"
    b"                break;\n"
    b"            }\n"
    b"        }\n"
    b"        if (v1a != nullptr) return;\n"
    b"        end();\n"))

# Sondage du livre au début de movement : DemoTimeKeeper::isDemoEnd est faux tant que la démo est en pause.
PATCHES["DemoExecutor"]["edits"].append((
    b"void DemoExecutor::movement() {\n",
    b"void DemoExecutor::movement() {\n"
    b"    for (V1AttenteLivre& v1a : gV1Attente) if (v1a.e == this) {\n"
    b"        const bool occ = v1LivreOccupe();\n"
    b"        if (v1a.etat == 1 && occ) { v1a.etat = 2; std::fprintf(stderr, \"[v1-attente] %s : livre occupe (fermeture ou tournage)\\n\", mSheetName); }\n"
    b"        if (v1a.etat == 1 || occ) {\n"
    b"            std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(), std::mem_func(&DemoTalkAnimCtrl::updateDemo));\n"
    b"            return;\n"
    b"        }\n"
    b"        std::fprintf(stderr, \"[v1-attente] %s : livre libre, fin de la demo (0x80137860)\\n\", mSheetName);\n"
    b"        v1a.e = nullptr; v1a.etat = 0; mTimeKeeper->mIsPaused = false;\n"
    b"        end();\n"
    b"        return;\n"
    b"    }\n"))

# 0x80147390 (appelé par 0x80137A70) : NameObjFunction::requestMovementOn (0x80339860) sur le texte du livre (objet +0x94),
# que la démo, qui fige tout ce qui n'est pas de sa distribution, avait arrêté ; sans lui, le bouton A n'apparaît jamais.
PATCHES["StoryBookText"]["edits"] = PATCHES["StoryBookText"].get("edits", []) + [(
    b"bool v1StoryBookTextTryWaitButton(V1StoryBookText* t) { return t->tryWaitButton(); }",
    b"void v1StoryBookTextMouvement(V1StoryBookText* t) { NameObjFunction::requestMovementOn(t); }\n"
    b"bool v1StoryBookTextTryWaitButton(V1StoryBookText* t) { return t->tryWaitButton(); }")]
