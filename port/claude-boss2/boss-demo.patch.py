# Démos du boss DinoPackunBaby : Mario posé par les points nommés de la carte, comme le DOL (session pnj, 11 novembre 2026).
# À charger dans patches.py après la définition de PATCHES["DinoPackunBaby"] (source livrée non modifiée, edits ajoutés) :
#   exec(open(str(BASE/"claude-boss2/boss-demo.patch.py"),encoding="utf-8").read())
#
# Écart vu sur c206 (partie de Nicolas du 11 nov. 18:24 et rafale b2 de claude-boss2) : pendant la démo d'éclosion, Mario rebondit
# sur l'œuf dans une mauvaise direction, sort de l'image puis réapparaît couché au premier plan.
# DOL : startScene 0x800B8C40 pose Mario par MR::setPlayerPos(const char*) sur un GeneralPos de SorajimaBossZoneMap :
#   démo avec Mario marionnette (éclosion) : « ベビーディノパックンデモ位置 » (0x806712F8), local (0,1000,0), rotation (0,0,0) ;
#   autres démos (transformation, mort) : « プレイヤーデモ位置（ベビーディノパックン戦） » (0x80671318), local (-45,56,1016), rotation (95,3,185).
#   Fin de l'éclosion (0x800BAD20) : MR::setPlayerPos(« プレイヤーデモ位置… ») (0x80671990), pas setPlayerPosAndWait.
# Le port posait Mario par une position seule (TVec3f) : Mario gardait l'orientation de son arrivée, et l'animation
# DemoBattleStartDinoPackunBaby, relative à Mario, partait dans une autre direction.
# PETARI_BOSS_DEMO_ANCIEN=1 rétablit l'ancien placement, pour comparer dans le même build.

_BOSS_DEMO = b"\203\170\203\162\201\133\203\146\203\102\203\155\203\160\203\142\203\116\203\223\203\146\203\202\210\312\222\165"
_JOUEUR_DEMO = (b"\203\166\203\214\203\103\203\204\201\133\203\146\203\202\210\312\222\165\201\151"
                b"\203\170\203\162\201\133\203\146\203\102\203\155\203\160\203\142\203\116\203\223\220\355\201\152")
def _c(s):
    return b'"' + b"".join(b"\\%03o" % c for c in s) + b'"'

_ANCIEN_JOUEUR = b"TVec3f(mDemoPos.x - 44.82f, mDemoPos.y - 943.66f, mDemoPos.z + 1015.96f)"
_D = PATCHES["DinoPackunBaby"]
_D["edits"] = _D.get("edits", []) + [
    (b"        MR::setPlayerPos(mDemoPos);\n",
     b"        if (std::getenv(\"PETARI_BOSS_DEMO_ANCIEN\")) MR::setPlayerPos(mDemoPos);\n"
     b"        else MR::setPlayerPos(" + _c(_BOSS_DEMO) + b");  // 0x800B8C40, demo marionnette\n"
     b"        std::fprintf(stderr, \"[boss-demo] eclosion : Mario pose (%s)\\n\", std::getenv(\"PETARI_BOSS_DEMO_ANCIEN\") ? \"ancien\" : \"point nomme\");\n"),
    (b"        MR::setPlayerPosAndWait(" + _ANCIEN_JOUEUR + b");\n",
     b"        if (std::getenv(\"PETARI_BOSS_DEMO_ANCIEN\")) MR::setPlayerPosAndWait(" + _ANCIEN_JOUEUR + b");\n"
     b"        else MR::setPlayerPos(" + _c(_JOUEUR_DEMO) + b");  // 0x800BAD20, fin de demo\n"),
]
_D["all"] = _D.get("all", []) + [
    (b"        MR::setPlayerPos(" + _ANCIEN_JOUEUR + b");\n",
     b"        if (std::getenv(\"PETARI_BOSS_DEMO_ANCIEN\")) MR::setPlayerPos(" + _ANCIEN_JOUEUR + b");\n"
     b"        else MR::setPlayerPos(" + _c(_JOUEUR_DEMO) + b");  // 0x800B8C40, demo sans marionnette\n"),
]
