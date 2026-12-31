# Texte du livre invisible pendant la démo de Bowser (c200, 11 novembre) : sonde et correctif (claude-village/koopa).
# Trace : début et fin de l'animation « Appear » du texte. Correctif (sauf PETARI_V1_TEXTE_SANS_MOUVEMENT) : le texte reprend
# son mouvement à l'ouverture d'un texte de démo.
_T = PATCHES["StoryBookText"]
_T["prefix"] = _T.get("prefix", b"") + b"#include <cstdlib>\n"
_T["edits"] = _T.get("edits", []) + [
    (b"    openLabel(label, -1);\n    NameObjFunction::requestMovementOn(mButton);\n",
     b"    openLabel(label, -1);\n    NameObjFunction::requestMovementOn(mButton);\n"
     b"    if (!std::getenv(\"PETARI_V1_TEXTE_SANS_MOUVEMENT\")) NameObjFunction::requestMovementOn(this);\n"),
    (b"    if (MR::isFirstStep(this)) MR::startAnim(this, \"Appear\", 0);\n"
     b"    if (MR::isAnimStopped(this, 0)) setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvWait));\n",
     b"    if (MR::isFirstStep(this)) { MR::startAnim(this, \"Appear\", 0); std::fprintf(stderr, \"[v1-texte] apparition demarree\\n\"); }\n"
     b"    if (MR::isAnimStopped(this, 0)) { std::fprintf(stderr, \"[v1-texte] apparu (pas %d)\\n\", int(getNerveStep())); setNerve(GET_NERVE(V1StoryBookText, V1StoryBookTextNrvWait)); }\n"),
]
