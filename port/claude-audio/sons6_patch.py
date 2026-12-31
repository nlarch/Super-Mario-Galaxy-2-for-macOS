# Objets generes en cours de jeu (Star Bits d'un bloc de glace, d'un buisson, d'un objet cache) : sons perdus en mode diagnostic.
# 1. Ramassage d'un Star Bit : le vrai StarPieceDirector::gotByPlayer (0x80316290) ajoute le Star Bit et joue SE_SY_STAR_PIECE_GET.
#    Le raccourci PETARI_DIAG_PLACEMENT de NativeKuriboPickups::getStarAtSource n'ajoutait que le compteur, sans son.
#    On passe par le vrai chemin du port (StarPieceDirector::gotByPlayer), dont le compteur accepte deja le mode diagnostic.
PATCHES["NativeKuriboPickups"]["edits"].append((
    b'bool getStarAtSource(StarPiece& piece){\n if(std::getenv("PETARI_DIAG_PLACEMENT")){MR::addStarPiece(1);return true;}\n',
    b'bool getStarAtSource(StarPiece& piece){\n if(std::getenv("PETARI_DIAG_PLACEMENT"))return MR::gotByPlayer();\n'))
# 2. Apparition : le vrai StarPieceDirector::appearPiece (0x80315D90) joue l'action OjStarPieceBurst (W sous l'eau) sur le premier
#    Star Bit lance, quelle que soit la source. Le port ne la jouait que pour les sources enregistrees par NativeKuriboPickups.
#    Meme son que la ligne d'ActionSound StarPiece/OjStarPieceBurst (SE_OJ_STAR_PIECE_BURST, type 0, sur le Star Bit).
_SPD = BASE / "orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-kuribo-pickups-v1/candidate-v1"
PATCHES.setdefault("StarPieceDirector", {"source": _SPD / "generated/StarPieceDirector.cpp", "object": "StarPieceDirector.o",
                                         "recipe": "compile-spd.json", "edits": []})
PATCHES["StarPieceDirector"]["edits"].append((
        b'if(generated){NativeKuriboPickups::afterStarLaunch(*appearPiece);if(firstSuccess)NativeKuriboPickups::playStarBurst(*appearPiece,MR::isInWater(rVec));}',
        b'if(generated){NativeKuriboPickups::afterStarLaunch(*appearPiece);if(firstSuccess)NativeKuriboPickups::playStarBurst(*appearPiece,MR::isInWater(rVec));}\n'
        b'            else if(firstSuccess)g2StarBurst(*appearPiece,MR::isInWater(rVec));'))
# Meme envoi que la queue d'action du port (NativeKuriboPickups::cue, type 0) : identifiant du convertisseur, son positionnel sur le Star Bit.
PATCHES["StarPieceDirector"]["edits"].append((b"bool MR::gotByPlayer() {\n",
    b"static void g2StarBurst(StarPiece& piece,bool water){\n"
    b"    auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();if(!converter)return;\n"
    b"    const JAISoundID id=converter->getSoundID(water?\"SE_OJ_STAR_PIECE_BURST_W\":\"SE_OJ_STAR_PIECE_BURST\");\n"
    b"    if(static_cast<u32>(id)!=0xffffffffu)MR::startSound(&piece,id,-1,-1);\n"
    b"}\n"
    b"bool MR::gotByPlayer() {\n"))
PATCHES["StarPieceDirector"]["prefix"] = PATCHES["StarPieceDirector"].get("prefix", b"") + b'#include "Game/AudioLib/AudSoundNameConverter.hpp"\n'
