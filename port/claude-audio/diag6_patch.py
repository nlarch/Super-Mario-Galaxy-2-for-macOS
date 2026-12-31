# Mesure seulement, a ne pas livrer. Demande diag5 et StarPieceDirector (sons6) dans PATCHES : brancher avant sons6.
# PETARI_DIAG_STAR_GRAB=N : Mario pose sur le dernier Star Bit lance, N images apres. PETARI_DIAG_STAR_PLACED=IMAGE : Mario pose
# sur le premier Star Bit place d'un groupe. PETARI_DIAG_CAGE_AUTO : petit bloc de glace casse des que Mario est a moins de 900.
_SPD = BASE / "orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-kuribo-pickups-v1/candidate-v1"
PATCHES.setdefault("StarPieceDirector", {"source": _SPD / "generated/StarPieceDirector.cpp", "object": "StarPieceDirector.o",
                                         "recipe": "compile-spd.json", "edits": []})
PATCHES["StarPieceDirector"]["prefix"] = PATCHES["StarPieceDirector"].get("prefix", b"") + b"#include <cstdio>\n#include <cstdlib>\n"
PATCHES["StarPieceDirector"]["edits"] += [
    (b"bool MR::gotByPlayer() {\n",
     b"static StarPiece* sG2DiagStar=nullptr;\n"
     b"const void* g2DiagStarPos(TVec3f& out){if(!sG2DiagStar||MR::isDead(sG2DiagStar))return nullptr;out=sG2DiagStar->mPosition;return sG2DiagStar;}\n"
     b"bool MR::gotByPlayer() {\n"),
    (b"            appearPiece->launch(rVec, f1, f2, a3, a2);\n",
     b"            appearPiece->launch(rVec, f1, f2, a3, a2);\n"
     b"            if(std::getenv(\"PETARI_DIAG_STAR_GRAB\")){sG2DiagStar=appearPiece;if(firstSuccess)std::fprintf(stderr,\"[diag-star] lance genere=%d hote=%s n=%d\\n\",int(generated),pNameObj?pNameObj->mName:\"?\",int(a1));}\n"),
    (b"bool StarPieceDirector::gotByPlayer() {\n",
     b"bool StarPieceDirector::gotByPlayer() {\n    std::fprintf(stderr, \"[diag-star] gotByPlayer\\n\");\n"),
]
PATCHES["StarPiece"]["edits"] += [
    (b"void StarPiece::appearFromGroup() {\n",
     b"static StarPiece* sG2DiagGroupStar=nullptr;\n"
     b"bool g2DiagGroupStarPos(TVec3f& out){if(!sG2DiagGroupStar||MR::isDead(sG2DiagGroupStar))return false;out=sG2DiagGroupStar->mPosition;return true;}\n"
     b"void StarPiece::appearFromGroup() {\n    if(!sG2DiagGroupStar)sG2DiagGroupStar=this;\n"),
]
PATCHES["NativeKuriboPickups"]["edits"].append((
    b'if(std::getenv("PETARI_DIAG_PLACEMENT")){r.normalPickups.starCount+=delta;return;}',
    b'if(std::getenv("PETARI_DIAG_PLACEMENT")){r.normalPickups.starCount+=delta;std::fprintf(stderr,"[diag-star] compteur +%d\\n",delta);return;}'))
PATCHES["CrystalCage"]["edits"].append((
    b"if (autoTest && MR::isStep(this, 200) && MR::calcDistanceToPlayer(this) < 900.0f)",
    b"if (autoTest && MR::isGreaterStep(this, 200) && MR::calcDistanceToPlayer(this) < 900.0f)"))
PATCHES["NativeMarioFixture"]["prefix"] = PATCHES["NativeMarioFixture"]["prefix"].replace(b"static void diagTeleport(unsigned long long tick){\n",
    b"const void* g2DiagStarPos(TVec3f& out);\nbool g2DiagGroupStarPos(TVec3f& out);\n"
    b"static void diagTeleport(unsigned long long tick){\n"
    b"    if(const char* g=std::getenv(\"PETARI_DIAG_STAR_GRAB\")){static int seen=0;static const void* last=nullptr;TVec3f c;const void* id=g2DiagStarPos(c);if(id!=last){last=id;seen=0;}int n=0;unsigned long long w0=0,w1=~0ull;std::sscanf(g,\"%d:%llu:%llu\",&n,&w0,&w1);"
    b"if(id&&tick>=w0&&tick<=w1&&++seen>=n&&seen<n+20){MR::setPlayerPos(c);if(seen==n)std::fprintf(stderr,\"[diag-star] Mario sur le Star Bit lance %.0f,%.0f,%.0f image %llu\\n\",c.x,c.y,c.z,tick);}}\n"
    b"    if(const char* g=std::getenv(\"PETARI_DIAG_STAR_PLACED\")){TVec3f c;const unsigned long long t0=std::strtoull(g,nullptr,10);if(tick>=t0&&tick<t0+20&&g2DiagGroupStarPos(c)){MR::setPlayerPos(c);if(tick==t0)"
    b"std::fprintf(stderr,\"[diag-star] Mario sur le Star Bit place %.0f,%.0f,%.0f image %llu\\n\",c.x,c.y,c.z,tick);}}\n", 1)
