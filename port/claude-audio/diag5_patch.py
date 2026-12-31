# Mesure seulement, a ne pas livrer : PETARI_DIAG_COIN_GRAB=N pose Mario sur la derniere piece d'ennemi apparue, N images apres.
PATCHES["NativeCompositionCoinPool"]["prefix"] = PATCHES["NativeCompositionCoinPool"].get("prefix", b"") + b"#include <cstdio>\n"
PATCHES["NativeCompositionCoinPool"]["edits"] += [
    (b"void appearCoin(Coin& coin){\n",
     b"}\nstatic Coin* sG2DiagCoin=nullptr;\nnamespace NativeCompositionCoinPool {\nvoid appearCoin(Coin& coin){\n"
     b"    if(std::getenv(\"PETARI_DIAG_COIN_GRAB\"))sG2DiagCoin=&coin;\n"),
    (b"bool getCoin(Coin& coin,HitSensor* sender,HitSensor* receiver){\n",
     b"bool getCoin(Coin& coin,HitSensor* sender,HitSensor* receiver){\n"
     b"    std::fprintf(stderr,\"[diag-coin] prise piece du pool %.0f,%.0f,%.0f\\n\",coin.mPosition.x,coin.mPosition.y,coin.mPosition.z);\n"
     b"    if(&coin==sG2DiagCoin)sG2DiagCoin=nullptr;\n"),
]
PATCHES["NativeCompositionCoinPool"]["edits"].append((b"namespace NativeCompositionGeneratedCoinLifecycle {\n",
    b"const void* g2DiagCoinPos(TVec3f& out){if(!sG2DiagCoin||MR::isDead(sG2DiagCoin))return nullptr;out=sG2DiagCoin->mPosition;return sG2DiagCoin;}\n"
    b"namespace NativeCompositionGeneratedCoinLifecycle {\n"))
PATCHES["NativeMarioFixture"]["prefix"] = PATCHES["NativeMarioFixture"]["prefix"].replace(b"static void diagTeleport(unsigned long long tick){\n",
    b"const void* g2DiagCoinPos(TVec3f& out);\n"
    b"static void diagTeleport(unsigned long long tick){\n"
    b"    if(const char* g=std::getenv(\"PETARI_DIAG_COIN_GRAB\")){static int seen=0;static const void* last=nullptr;TVec3f c;const void* id=g2DiagCoinPos(c);if(id!=last){last=id;seen=0;}const int n=std::atoi(g);"
    b"if(id&&++seen>=n&&seen<n+20){MR::setPlayerPos(c);if(seen==n)std::fprintf(stderr,\"[diag-coin] Mario sur la piece %.0f,%.0f,%.0f image %llu\\n\",c.x,c.y,c.z,tick);}}\n", 1)
