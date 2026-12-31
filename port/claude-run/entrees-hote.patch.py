# entrees-hote (8 novembre, integration, demande du pilotage) : un run de test ignore les vraies entrees de l'hote.
# Cas vu sur c190 (etape passages, analyse de cap-v1) : pendant environ 30 s, quelqu'un a pris la main sur la fenetre de
# test (clavier ou manette reels) et a deplace Mario, et l'etape a echoue sans regression.
# Sous PETARI_ENTREES_HOTE=0, que run.sh pose pour tout run qui n'est pas une partie de Nicolas (dossier partie-*), on
# neutralise, juste apres KPADRead et avant tout traitement du jeu :
#   - boutons de la telecommande ;
#   - stick du Nunchuk, ou boutons et sticks de la manette classique ;
#   - pointeur (dpd_valid_fg = 0) ;
#   - accelerometres figes a leur premiere valeur lue, donc aucune secousse reelle.
# Les entrees scriptees (PETARI_V1_TOUCHES, PETARI_V1_POINTEUR, PETARI_DIAG_A, aides du stick, secousse simulee) sont
# injectees plus loin, dans WPadButton, WPadPointer, WPadStick et WPadHVSwing::update : elles passent toujours.
# Trace : les 8 premieres vraies touches lues, gardees ou ignorees, et la mise en route du filtre.
# Non couvert : Cmd-Q et la fermeture de fenetre, traites par l'hote (aurora), hors du code du jeu.
PATCHES["WPadHolder"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/System/WPadHolder.cpp",
    "object": "WPadHolder.cpp.o",
    "prefix": b"#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n",
    "edits": [
        (b"        pReadData->mValidStatusCount = KPADRead(chan, pReadData->mStatusArray, KPAD_STATUS_ARRAY_SIZE);\n",
         b"        pReadData->mValidStatusCount = KPADRead(chan, pReadData->mStatusArray, KPAD_STATUS_ARRAY_SIZE);\n"
         b"        {\n"
         b"            static const char* const eh = std::getenv(\"PETARI_ENTREES_HOTE\");\n"
         b"            static const bool ignorer = eh && std::strcmp(eh, \"0\") == 0;\n"
         b"            static bool annonce = false;\n"
         b"            static int vues = 0;\n"
         b"            static bool fige[WPAD_MAX_CONTROLLERS] = {};\n"
         b"            static KPADStatus repos[WPAD_MAX_CONTROLLERS];\n"
         b"            if (ignorer && !annonce) { annonce = true; std::fprintf(stderr, \"[entrees-hote] run de test : vraies entrees de l'hote ignorees\\n\"); }\n"
         b"            for (s32 k = 0; k < pReadData->mValidStatusCount && k < KPAD_STATUS_ARRAY_SIZE; k++) {\n"
         b"                KPADStatus* s = &pReadData->mStatusArray[k];\n"
         b"                if (s->hold != 0 && vues < 8) { vues++; std::fprintf(stderr, \"[entrees-hote] vraie touche lue chan=%d hold=0x%x %s\\n\", (int)chan, (unsigned)s->hold, ignorer ? \"ignoree\" : \"gardee\"); }\n"
         b"                if (!ignorer) continue;\n"
         b"                if (!fige[chan]) { fige[chan] = true; repos[chan] = *s; }\n"
         b"                const KPADStatus& r = repos[chan];\n"
         b"                s->hold = 0; s->trig = 0; s->release = 0;\n"
         b"                s->acc = r.acc; s->acc_value = r.acc_value; s->acc_speed = r.acc_speed; s->acc_vertical = r.acc_vertical;\n"
         b"                s->dpd_valid_fg = 0;\n"
         b"                if (s->dev_type == WPAD_DEV_CLASSIC) {\n"
         b"                    s->ex_status.cl.hold = 0; s->ex_status.cl.trig = 0; s->ex_status.cl.release = 0;\n"
         b"                    s->ex_status.cl.lstick.x = 0; s->ex_status.cl.lstick.y = 0; s->ex_status.cl.rstick.x = 0; s->ex_status.cl.rstick.y = 0;\n"
         b"                    s->ex_status.cl.ltrigger = 0; s->ex_status.cl.rtrigger = 0;\n"
         b"                } else {\n"
         b"                    s->ex_status.fs.stick.x = 0; s->ex_status.fs.stick.y = 0;\n"
         b"                    if (r.dev_type == s->dev_type) { s->ex_status.fs.acc = r.ex_status.fs.acc; s->ex_status.fs.acc_value = r.ex_status.fs.acc_value; s->ex_status.fs.acc_speed = r.ex_status.fs.acc_speed; }\n"
         b"                }\n"
         b"            }\n"
         b"        }\n"),
    ],
}
