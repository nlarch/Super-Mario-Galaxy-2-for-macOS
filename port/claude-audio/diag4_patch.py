# Mesure seulement, a ne pas livrer : mort forcee d'un Takobo pres de Mario et trace des apparitions de pieces.
PATCHES["NativeTakoboBehavior"]["edits"].append((b"void control(Takobo& a){auto& p=current(a);\n",
    b"void control(Takobo& a){auto& p=current(a);\n"
    b" if(std::getenv(\"PETARI_DIAG_TAKOBO_KILL\")&&(*MR::getPlayerPos()-a.mPosition).length()<700.0f&&press(p,0))std::fprintf(stderr,\"[diag-takobo] mort forcee %.0f,%.0f,%.0f\\n\",a.mPosition.x,a.mPosition.y,a.mPosition.z);\n"))
PATCHES["CoinHolder"]["prefix"] = PATCHES["CoinHolder"].get("prefix", b"") + b"#include <cstdio>\n"
PATCHES["CoinHolder"]["edits"].append((b'    if (!(generated ? EventFunction::isStartCometEvent("Dark") : MR::isGalaxyDarkCometAppearInCurrentStage()) && appeared) {\n',
    b'    std::fprintf(stderr, "[audio-coin] appeared=%d generated=%d dark=%d\\n", (int)appeared, (int)generated,\n'
    b'                 (int)(generated ? EventFunction::isStartCometEvent("Dark") : MR::isGalaxyDarkCometAppearInCurrentStage()));\n'
    b'    if (!(generated ? EventFunction::isStartCometEvent("Dark") : MR::isGalaxyDarkCometAppearInCurrentStage()) && appeared) {\n'))
PATCHES["CoinHolder"]["edits"].append((b'    CoinHostInfo* pHostInfo = findHostInfo(pObj);\n    if (pHostInfo == nullptr) {\n',
    b'    CoinHostInfo* pHostInfo = findHostInfo(pObj);\n    if (pHostInfo == nullptr) {\n        std::fprintf(stderr, "[audio-coin] sans hote\\n");\n'))
PATCHES["Kuribo"]["edits"].append((b"void Kuribo::exeWander() {\n",
    b"void Kuribo::exeWander() {\n"
    b"    if (std::getenv(\"PETARI_DIAG_KURIBO_KILL\") && mNativeG2Profile && (*MR::getPlayerPos() - mPosition).length() < 700.0f) {\n"
    b"        std::fprintf(stderr, \"[diag-kuribo] ecrase force %.0f,%.0f,%.0f\\n\", mPosition.x, mPosition.y, mPosition.z);\n"
    b"        setNerve(GET_NERVE(Kuribo, KuriboNrvFlatDown));\n"
    b"        return;\n"
    b"    }\n"))
