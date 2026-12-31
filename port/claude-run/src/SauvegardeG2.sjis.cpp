#include <cstdlib>
// Blocs utilisateur de GameData.bin au format G2 : PLAY, FLG1, STF1, VLE1, GALA, SSWM.
// Format relevé sur les vraies sauvegardes (claude-v1/saves) et la lecture du DOL. Tables générées depuis le DOL : tables_g2.inc.
#include "SauvegardeG2.hpp"
#include "Game/System/BinaryDataChunkHolder.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/System/GameSystemSceneController.hpp"
#include "Game/Util/SingletonHolder.hpp"
#include "Game/System/GameDataGalaxyStorage.hpp"
#include "Game/System/GameDataHolder.hpp"
#include "Game/System/GameDataPlayerStatus.hpp"
#include "Game/System/SaveDataHandleSequence.hpp"
#include "Game/System/SaveDataHandler.hpp"
#include "Game/System/UserFile.hpp"
#include "Game/Util/HashUtil.hpp"
#include <revolution/os.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
struct ValeurG2 { const char* nom; u16 defaut; };
struct GalaxieNom { const char* nom; u8 scenarios; };
#include "tables_g2.inc"
const int cNbDrapeaux = sizeof(cDrapeaux) / sizeof(cDrapeaux[0]);
const int cNbValeurs = sizeof(cValeurs) / sizeof(cValeurs[0]);
const int cNbGalaxies = sizeof(cGalaxies) / sizeof(cGalaxies[0]);
const int cMaxScenarios = 16;
const u32 sig(const char* s) { return (u32(u8(s[0])) << 24) | (u32(u8(s[1])) << 16) | (u32(u8(s[2])) << 8) | u8(s[3]); }

struct Attribut { const char* nom; u16 taille; };
const Attribut cJoueur[] = {{"mPlayerLeft", 1}, {"mStockedStarPieceNum", 2}, {"mStockedCoinNum", 2}, {"mLast1upCoinNum", 2}, {"mFlag", 1}};
const Attribut cGalaxie[] = {{"mGalaxyName", 2}, {"mDataSize", 2}, {"mScenarioNum", 1}, {"mGalaxyState", 1}, {"mFlag", 1}};
const Attribut cScenario[] = {{"mMissNum", 1}, {"mBestTime", 4}, {"mFlag", 1}};
template <int N> u32 tailleDonnees(const Attribut (&a)[N]) { u32 t = 0; for (int i = 0; i < N; i++) t += a[i].taille; return t; }
template <int N> u32 tailleEntete(const Attribut (&)[N]) { return 4 + N * 4; }
template <int N> u32 ecrireEntete(u8* p, const Attribut (&a)[N]) {
    using namespace SauvegardeG2;
    u16 o = 0;
    ecrit16(p, N);
    for (int i = 0; i < N; i++) {
        ecrit16(p + 4 + i * 4, u16(MR::getHashCode(a[i].nom)));
        ecrit16(p + 6 + i * 4, o);
        o += a[i].taille;
    }
    ecrit16(p + 2, o);
    return 4 + N * 4;
}
const u8* champ(const u8* entete, const u8* donnees, const char* nom) {
    using namespace SauvegardeG2;
    const u16 h = u16(MR::getHashCode(nom));
    for (u32 i = 0, n = lu16(entete); i < n; i++)
        if (lu16(entete + 4 + i * 4) == h) return donnees + lu16(entete + 6 + i * 4);
    return nullptr;
}
u32 lu(const u8* entete, const u8* donnees, const char* nom, int taille) {
    using namespace SauvegardeG2;
    const u8* p = champ(entete, donnees, nom);
    return !p ? 0 : taille == 1 ? *p : taille == 2 ? lu16(p) : lu32(p);
}

struct ScenarioG2 { u8 manques; u32 temps; u8 drapeaux; };
struct GalaxieG2 { u8 etat; u8 drapeaux; ScenarioG2 scenarios[cMaxScenarios]; };
struct Etat {
    GameDataHolder* holder;
    Etat* suivant;
    bool drapeaux[cNbDrapeaux];
    u16 valeurs[cNbValeurs];
    u8 graines[0x60];
    u16 ticoFaim[16];
    u8 monde[8];
    u8 mondeCourant;
    u16 pieces, dernier1up;
    u8 drapeauJoueur;
    GalaxieG2 galaxies[cNbGalaxies];
};
// Hors des tas de scène : l'écran de fichiers crée ses propres holders et son tas disparaît avec lui.
// Le plus récent est en tête : une adresse réutilisée retrouve donc le bon état.
Etat* gEtats = nullptr;
Etat* etatDe(const GameDataHolder* h) {
    for (Etat* e = gEtats; e; e = e->suivant)
        if (e->holder == h) return e;
    OSPanic(__FILE__, __LINE__, "SauvegardeG2 : holder inconnu");
    return nullptr;
}

class Bloc : public BinaryDataChunkBase {
public:
    explicit Bloc(Etat* e) : mEtat(e) {}
    void initializeData() override {}
    Etat* mEtat;
};
class BlocJoueur final : public Bloc {
public:
    using Bloc::Bloc;
    u32 makeHeaderHashCode() const override { return tailleEntete(cJoueur) + tailleDonnees(cJoueur); }
    u32 getSignature() const override { return sig("PLAY"); }
    s32 serialize(u8* p, u32) const override {
        using namespace SauvegardeG2;
        const GameDataPlayerStatus* j = mEtat->holder->mPlayerStatus;
        const u32 t = ecrireEntete(p, cJoueur);
        u8* d = p + t;
        *const_cast<u8*>(champ(p, d, "mPlayerLeft")) = u8(j->mPlayerLeft);
        ecrit16(const_cast<u8*>(champ(p, d, "mStockedStarPieceNum")), u16(j->mStockedStarPiece));
        ecrit16(const_cast<u8*>(champ(p, d, "mStockedCoinNum")), mEtat->pieces);
        ecrit16(const_cast<u8*>(champ(p, d, "mLast1upCoinNum")), mEtat->dernier1up);
        *const_cast<u8*>(champ(p, d, "mFlag")) = mEtat->drapeauJoueur;
        return t + tailleDonnees(cJoueur);
    }
    s32 deserialize(const u8* p, u32 n) override {
        using namespace SauvegardeG2;
        GameDataPlayerStatus* j = mEtat->holder->mPlayerStatus;
        const u32 t = 4 + lu16(p) * 4;
        const u8* d = p + t;
        j->mPlayerLeft = u16(lu(p, d, "mPlayerLeft", 1));
        j->mStockedStarPiece = lu(p, d, "mStockedStarPieceNum", 2);
        mEtat->pieces = u16(lu(p, d, "mStockedCoinNum", 2));
        mEtat->dernier1up = u16(lu(p, d, "mLast1upCoinNum", 2));
        mEtat->drapeauJoueur = u8(lu(p, d, "mFlag", 1));
        return t + lu16(p + 2) <= n ? 0 : 3;
    }
};
class BlocDrapeaux final : public Bloc {
public:
    using Bloc::Bloc;
    u32 makeHeaderHashCode() const override { return MR::getHashCode("2bytes/flag"); }
    u32 getSignature() const override { return sig("FLG1"); }
    s32 serialize(u8* p, u32) const override {
        for (int i = 0; i < cNbDrapeaux; i++)
            SauvegardeG2::ecrit16(p + i * 2, (MR::getHashCode(cDrapeaux[i]) & 0x7FFF) | (mEtat->drapeaux[i] ? 0x8000 : 0));
        return cNbDrapeaux * 2;
    }
    s32 deserialize(const u8* p, u32 n) override {
        s32 erreur = 0;
        for (u32 i = 0; i < n / 2; i++) {
            const u16 mot = SauvegardeG2::lu16(p + i * 2);
            int trouve = -1;
            for (int k = 0; k < cNbDrapeaux; k++)
                if ((MR::getHashCode(cDrapeaux[k]) & 0x7FFF) == (mot & 0x7FFF)) trouve = k;
            if (trouve < 0) erreur = 1;
            else mEtat->drapeaux[trouve] = (mot & 0x8000) != 0;
        }
        return erreur;
    }
};
class BlocTicoFaim final : public Bloc {
public:
    using Bloc::Bloc;
    u32 makeHeaderHashCode() const override { return MR::getHashCode("SaveDataStorageTicoFat") + 0x120; }
    u32 getSignature() const override { return sig("STF1"); }
    s32 serialize(u8* p, u32) const override {
        std::memcpy(p, mEtat->graines, 0x60);
        for (int i = 0; i < 16; i++) SauvegardeG2::ecrit16(p + 0x60 + i * 2, mEtat->ticoFaim[i]);
        return 0x80;
    }
    s32 deserialize(const u8* p, u32) override {
        std::memcpy(mEtat->graines, p, 0x60);
        for (int i = 0; i < 16; i++) mEtat->ticoFaim[i] = SauvegardeG2::lu16(p + 0x60 + i * 2);
        return 0;
    }
};
class BlocValeurs final : public Bloc {
public:
    using Bloc::Bloc;
    u32 makeHeaderHashCode() const override { return getSignature(); }
    u32 getSignature() const override { return sig("VLE1"); }
    s32 serialize(u8* p, u32) const override {
        for (int i = 0; i < cNbValeurs; i++) {
            SauvegardeG2::ecrit16(p + i * 4, u16(MR::getHashCode(cValeurs[i].nom)));
            SauvegardeG2::ecrit16(p + i * 4 + 2, mEtat->valeurs[i]);
        }
        return cNbValeurs * 4;
    }
    s32 deserialize(const u8* p, u32 n) override {
        s32 erreur = 0;
        for (u32 i = 0; i < n / 4; i++) {
            const u16 h = SauvegardeG2::lu16(p + i * 4);
            int trouve = -1;
            for (int k = 0; k < cNbValeurs; k++)
                if (u16(MR::getHashCode(cValeurs[k].nom)) == h) trouve = k;
            if (trouve < 0) erreur = 1;
            else mEtat->valeurs[trouve] = SauvegardeG2::lu16(p + i * 4 + 2);
        }
        return erreur;
    }
};
class BlocGalaxies final : public Bloc {
public:
    using Bloc::Bloc;
    u32 makeHeaderHashCode() const override { return tailleEntete(cGalaxie) + tailleDonnees(cScenario) + 2; }
    u32 getSignature() const override { return sig("GALA"); }
    s32 serialize(u8* p, u32) const override {
        using namespace SauvegardeG2;
        ecrit16(p, u16(cNbGalaxies));
        const u32 t1 = ecrireEntete(p + 2, cGalaxie);
        const u32 t2 = ecrireEntete(p + 2 + t1, cScenario);
        u32 o = 2 + t1 + t2;
        for (int i = 0; i < cNbGalaxies; i++) {
            GameDataSomeGalaxyStorage* g = stockage(cGalaxies[i].nom);
            const GalaxieG2& e = mEtat->galaxies[i];
            u8* d = p + o;
            ecrit16(d, u16(MR::getHashCode(cGalaxies[i].nom)));
            d[4] = cGalaxies[i].scenarios; d[5] = e.etat; d[6] = e.drapeaux;
            u32 taille = tailleDonnees(cGalaxie);
            for (int s = 0; s < cGalaxies[i].scenarios; s++, taille += tailleDonnees(cScenario)) {
                const ScenarioG2& sc = e.scenarios[s];
                u8 f = sc.drapeaux;
                if (g && s < 8) f = u8((f & ~5) | (g->hasPowerStar(s) ? 1 : 0) | (g->isAlreadyVisited(s) ? 4 : 0));
                d[taille] = sc.manques; ecrit32(d + taille + 1, sc.temps); d[taille + 5] = f;
            }
            ecrit16(d + 2, u16(taille));
            o += taille;
        }
        return o;
    }
    s32 deserialize(const u8* p, u32) override {
        using namespace SauvegardeG2;
        const u32 n = lu16(p);
        const u8* e1 = p + 2;
        const u8* e2 = e1 + 4 + lu16(e1) * 4;
        const u8* d = e2 + 4 + lu16(e2) * 4;
        const u32 t1 = lu16(e1 + 2), t2 = lu16(e2 + 2);
        s32 erreur = 0;
        for (u32 i = 0; i < n; i++) {
            const u16 nom = u16(lu(e1, d, "mGalaxyName", 2));
            const u32 taille = lu(e1, d, "mDataSize", 2);
            const u32 nb = lu(e1, d, "mScenarioNum", 1);
            if (!nom || !taille || !nb) return 2;
            int k = -1;
            for (int j = 0; j < cNbGalaxies; j++)
                if (u16(MR::getHashCode(cGalaxies[j].nom)) == nom) k = j;
            if (k < 0) erreur = 1;
            else {
                GameDataSomeGalaxyStorage* g = stockage(cGalaxies[k].nom);
                GalaxieG2& e = mEtat->galaxies[k];
                e.etat = u8(lu(e1, d, "mGalaxyState", 1));
                e.drapeaux = u8(lu(e1, d, "mFlag", 1));
                const u32 m = nb < cGalaxies[k].scenarios ? nb : cGalaxies[k].scenarios;
                for (u32 s = 0; s < m; s++) {
                    const u8* q = d + t1 + s * t2;
                    ScenarioG2& sc = e.scenarios[s];
                    sc.manques = u8(lu(e2, q, "mMissNum", 1));
                    sc.temps = lu(e2, q, "mBestTime", 4);
                    sc.drapeaux = u8(lu(e2, q, "mFlag", 1));
                    if (g && s < 8) {
                        const u8 bit = u8(1 << s);
                        g->mPowerStarOwnedFlags = u8((g->mPowerStarOwnedFlags & ~bit) | ((sc.drapeaux & 1) ? bit : 0));
                        g->mAlreadyVisitedFlags = u8((g->mAlreadyVisitedFlags & ~bit) | ((sc.drapeaux & 4) ? bit : 0));
                    }
                }
            }
            d += taille;
        }
        return erreur;
    }

private:
    // Le port ne monte que les galaxies présentes sur son disque : les autres n'existent que dans le fichier.
    GameDataSomeGalaxyStorage* stockage(const char* nom) const {
        GameDataAllGalaxyStorage* toutes = mEtat->holder->mAllGalaxyStorage;
        for (int j = 0; j < toutes->getGalaxyNum(); j++)
            if (!std::strcmp(toutes->getGalaxyStorage(j)->mGalaxyName, nom)) return toutes->getGalaxyStorage(j);
        return nullptr;
    }
};
class BlocMonde final : public Bloc {
public:
    using Bloc::Bloc;
    u32 makeHeaderHashCode() const override { return MR::getHashCode("SaveDataStorageWorldMap") * 9; }
    u32 getSignature() const override { return sig("SSWM"); }
    s32 serialize(u8* p, u32) const override { std::memcpy(p, mEtat->monde, 8); p[8] = mEtat->mondeCourant; return 9; }
    s32 deserialize(const u8* p, u32) override { std::memcpy(mEtat->monde, p, 8); mEtat->mondeCourant = p[8]; return 0; }
};
void vider(Etat* e) {
    for (bool& d : e->drapeaux) d = false;
    for (int i = 0; i < cNbValeurs; i++) e->valeurs[i] = cValeurs[i].defaut;
    std::memset(e->graines, 0, sizeof(e->graines));
    std::memset(e->ticoFaim, 0, sizeof(e->ticoFaim));
    std::memset(e->monde, 0, sizeof(e->monde));
    e->mondeCourant = 1;
    e->pieces = e->dernier1up = 0;
    e->drapeauJoueur = 0;
    std::memset(e->galaxies, 0, sizeof(e->galaxies));
}
}  // namespace

namespace SauvegardeG2 {
u16 lu16(const void* v) { const u8* p = static_cast<const u8*>(v); return u16((p[0] << 8) | p[1]); }
u32 lu32(const void* v) { const u8* p = static_cast<const u8*>(v); return (u32(lu16(p)) << 16) | lu16(p + 2); }
u64 lu64(const void* v) { const u8* p = static_cast<const u8*>(v); return (u64(lu32(p)) << 32) | lu32(p + 4); }
void ecrit16(void* v, u16 x) { u8* p = static_cast<u8*>(v); p[0] = u8(x >> 8); p[1] = u8(x); }
void ecrit32(void* v, u32 x) { u8* p = static_cast<u8*>(v); ecrit16(p, u16(x >> 16)); ecrit16(p + 2, u16(x)); }
void ecrit64(void* v, u64 x) { u8* p = static_cast<u8*>(v); ecrit32(p, u32(x >> 32)); ecrit32(p + 4, u32(x)); }
// Somme de mots 16 bits gros-boutistes et de leur inverse, comme sur Wii.
u32 somme(const u8* p, u32 taille) {
    u16 a = 0, b = 0;
    for (u32 i = 0; i + 1 < taille; i += 2) { const u16 w = lu16(p + i); a = u16(a + w); b = u16(b + u16(~w)); }
    return (u32(a) << 16) | b;
}
void brancher(GameDataHolder* h, BinaryDataChunkHolder* blocs) {
    Etat* e = static_cast<Etat*>(std::calloc(1, sizeof(Etat)));
    e->holder = h;
    e->suivant = gEtats;
    gEtats = e;
    vider(e);
    blocs->addChunk(new BlocJoueur(e));
    blocs->addChunk(new BlocDrapeaux(e));
    blocs->addChunk(new BlocTicoFaim(e));
    blocs->addChunk(new BlocValeurs(e));
    blocs->addChunk(new BlocGalaxies(e));
    blocs->addChunk(new BlocMonde(e));
}
void reinitialiser(GameDataHolder* h) { vider(etatDe(h)); }
int indiceDrapeau(const char* nom) {
    for (int i = 0; nom && i < cNbDrapeaux; i++)
        if (!std::strcmp(nom, cDrapeaux[i])) return i;
    return -1;
}
bool drapeau(const GameDataHolder* h, int i) { return etatDe(h)->drapeaux[i]; }
void poserDrapeau(GameDataHolder* h, int i, bool v) { etatDe(h)->drapeaux[i] = v; }
int indiceValeur(const char* nom) {
    for (int i = 0; nom && i < cNbValeurs; i++)
        if (!std::strcmp(nom, cValeurs[i].nom)) return i;
    return -1;
}
u16 valeur(const GameDataHolder* h, int i) { return etatDe(h)->valeurs[i]; }
void poserValeur(GameDataHolder* h, int i, u16 v) { etatDe(h)->valeurs[i] = v; }
const char* nomMorts() { return cNomMorts; }

// Crochet de test. PETARI_V1_SAUVE="creer:2;marquer;lire;fin" : une action par fin de séquence.
namespace {
void afficher(SaveDataHandleSequence* s) {
    GameDataHolder* h = s->mCurrentUserFile->mGameDataHolder;
    GameDataAllGalaxyStorage* g = h->mAllGalaxyStorage;
    std::fprintf(stderr, "[sauve] etat galaxies=%d %s creee=%d vies=%d perles=%d etoiles=%d\n", g->getGalaxyNum(), h->mName,
                 s->mCurrentUserFile->isCreated(), h->getPlayerLeft(), h->getStockedStarPieceNum(), h->calcCurrentPowerStarNum());
    for (int i = 0; i < cNbDrapeaux; i++)
        if (drapeau(h, i)) std::fprintf(stderr, "[sauve] drapeau %d\n", i);
    for (int i = 0; i < cNbValeurs; i++)
        if (valeur(h, i) != cValeurs[i].defaut) std::fprintf(stderr, "[sauve] valeur %d=%d\n", i, valeur(h, i));
}
}  // namespace
void testerSequence(SaveDataHandleSequence* s) {
    static const char* const script = std::getenv("PETARI_V1_SAUVE");
    static const char* suite = script;
    static unsigned images = 0;
    static bool preLu = false;
    if (!script || !suite || !s->mSaveDataHandler) return;
    ++images;
    if (s->isActive()) { preLu = true; return; }
    // Le logo attend la fin du préchargement : le test ne commence qu'à l'écran de fichiers.
    auto* c = SingletonHolder<GameSystem>::get()->mSceneController;
    if (!preLu || !c || std::strcmp(c->mCurrSceneControlInfo.mStage, "FileSelect")) {
        if (images == 9000) std::fprintf(stderr, "[sauve] ecran de fichiers non atteint\n");
        return;
    }
    if (!*suite) return;
    char action[32] = {};
    const char* fin = std::strchr(suite, ';');
    const size_t n = fin ? size_t(fin - suite) : std::strlen(suite);
    std::memcpy(action, suite, n < 31 ? n : 31);
    suite = fin ? fin + 1 : "";
    std::fprintf(stderr, "[sauve] action %s\n", action);
    if (!std::strncmp(action, "creer:", 6)) s->startCreateUserFile(std::atoi(action + 6));
    else if (!std::strncmp(action, "charger:", 8)) { s->startLoad(std::atoi(action + 8), true); afficher(s); }
    else if (!std::strcmp(action, "ecrire")) { s->mSaveDataHandler->storeUserFile(s->mCurrentUserFile); s->startSaveAll(); }
    else if (!std::strcmp(action, "marquer")) {
        GameDataHolder* h = s->mCurrentUserFile->mGameDataHolder;
        poserDrapeau(h, indiceDrapeau(cDrapeauOuverture), true);
        poserDrapeau(h, indiceDrapeau(cDrapeauGameOver), true);
        poserValeur(h, indiceValeur(cNomMorts), 5);
        h->addStockedStarPiece(14);
        h->setPowerStar("IslandFleetGalaxy", 1, true);
        afficher(s);
    }
    else if (!std::strcmp(action, "lire")) afficher(s);
    else if (!std::strcmp(action, "fin")) { std::fprintf(stderr, "[sauve] fin\n"); std::fflush(stderr); std::_Exit(0); }
}
}  // namespace SauvegardeG2
