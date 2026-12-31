# Fenêtre d'information de première découverte (« valider avec A ») : 1-Up, étoile d'invincibilité, etc.
# A exécuter dans patches.py après dialogues.patch.py (l'aide de test s'ancre sur l'aide PETARI_V1_PLACER).
#
# Vu chez Nicolas (c179, juste après un 1-Up) : deux grandes bandes vides, en haut et en bas, et le bouton A.
# Lu dans le DOL (exports claude-transfo/rea/info/) :
#  - InformationObserver::exeDisp (0x804799C0) : MR::appearInformationMessageUp(label, true), label de la table
#    du DOL (InformationObserverOneUp, ...), puis le drapeau de partie posé à la fermeture par A (une fois par fichier,
#    « １ＵＰキノコ解説 » pour le 1-Up, 0x8065D834), sauf si isPreventDisplayInformationMessage (0x800248D0, non porté).
#  - setMessage(label) (0x80479590) -> setTextBoxGameMessageRecursive (0x8002E8B0) -> getGameMessageDirect
#    (0x804C2FA0) : toutes les archives de messages ; le label est dans SystemMessage.arc.
#  - InformationMessage::appear (0x80479320) : fenêtre du haut montrée, fenêtres du centre ET du bas cachées.
#    Le port (SMG1) ne cachait jamais InfoWindowDown : c'est la bande vide du bas.

_HUD = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/hud-data-v29"
PATCHES["InformationMessage"] = {
    "source": _HUD / "InformationMessage.sjis.cpp",
    "object": "InformationMessage.o",
    "prefix": b"#include <cstdio>\n",
    "edits": [
        (b'        MR::showPaneRecursive(this, "InfoWindowUp");\n        MR::hidePaneRecursive(this, "InfoWindowCenter");\n    }\n',
         b'        MR::showPaneRecursive(this, "InfoWindowUp");\n        MR::hidePaneRecursive(this, "InfoWindowCenter");\n    }\n'
         b'    if (NativeStationedG2::active()) MR::hidePaneRecursive(this, "InfoWindowDown");\n'),
        (b'void InformationMessage::setMessage(const PetariChar16* pMessage) {\n',
         b'void InformationMessage::setMessage(const PetariChar16* pMessage) {\n'
         b'    {unsigned n=0;if(pMessage)while(pMessage[n])++n;std::fprintf(stderr,"[v1-info] texte %u caracteres\\n",n);}\n'),
    ],
}

# Le port garde sa table SMG1 ; il passe le texte déjà résolu (getLayoutMessageDirect) : on trace label et longueur.
PATCHES["InformationObserver"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Screen/InformationObserver.cpp",
    "object": "InformationObserver.cpp.o",
    "prefix": b"#include <cstdio>\n",
    "edits": [
        (b'        NATIVE_MILESTONE(sAttr[mType].mMessageId);',
         b'        NATIVE_MILESTONE(sAttr[mType].mMessageId);\n'
         b'        std::fprintf(stderr,"[v1-info] ouverture %s\\n",sAttr[mType].mMessageId);'),
    ],
}

# Aide de test (PETARI_V1_INFO=IMAGE) : à l'image IMAGE du niveau (diagTeleport, appelée à chaque image de
# IslandFleetGalaxy) puis 900 et 3000 images plus tard, appelle MR::explainOneUpIfAtFirst comme le ramassage d'un 1-Up ;
# une fois la fenêtre fermée par A, la fenêtre ne doit plus s'ouvrir (drapeau de partie).
# diagTeleport est dans le préfixe (ajouté après les modifications) : on modifie le préfixe.
_ANCRE = b'static void diagTeleport(unsigned long long tick){\n'
assert PATCHES["NativeMarioFixture"]["prefix"].count(_ANCRE) == 1, "information.patch.py : diagTeleport introuvable"
PATCHES["NativeMarioFixture"]["prefix"] = b"namespace MR { void explainOneUpIfAtFirst(); }\n" + PATCHES["NativeMarioFixture"]["prefix"].replace(_ANCRE,
    _ANCRE +
    b'    if(const char* inf=std::getenv("PETARI_V1_INFO")){const unsigned long long at=std::strtoull(inf,nullptr,10);'
    b'if(tick==at||tick==at+900||tick==at+3000){std::fprintf(stderr,"[v1-info] essai explainOneUpIfAtFirst image=%llu\\n",tick);MR::explainOneUpIfAtFirst();}}\n')

# Texte vide dans la bande du haut. Le message InformationObserverOneUp (SystemMessage.arc) contient des balises
# de couleur (groupe 0, balise 3). ReplaceMsbtBounded refusait toute balise hors des groupes 3 et 6 (UnsupportedTag) ;
# LayoutCoreUtil::setTextBoxMessage met alors, sous PETARI_DIAG_PLACEMENT, une chaîne vide sans rien dire.
# DOL ReplaceTagProcessor::Replace (0x8048C790) : table des groupes remplacés en 0x8064CAB8 = 5, 9, 3 ; toute autre
# balise est recopiée telle quelle (FUN_800410a0, longueur de la balise). Le tracé gère déjà la couleur (CustomTagProcessor).
# Groupes 5 et 9 : non portés à cette étape, toujours refusés.
PATCHES["NativePictureReplace"] = {
    "source": WORK / "macio-oneup-msbt-v1/v1/NativePictureReplace.sjis.cpp",
    "object": "NativePictureReplace.o",
    "recipe": "compile-lms.json",
    "extra_include": str(WORK / "macio-mario-source-move-v1/native/block-experiment/offline/pointer-picture-v17/include"),
    "edits": [
        (b'            if(token.tag.getGroup()!=3){result.status=MsbtStatus::UnsupportedTag;return result;}\n',
         b'            if(token.tag.getGroup()==5||token.tag.getGroup()==9){result.status=MsbtStatus::UnsupportedTag;return result;}\n'
         b'            if(token.tag.getGroup()!=3) {\n'
         b'                if(capacity-result.written<=token.consumedUnits){result.status=MsbtStatus::Capacity;return result;}\n'
         b'                for(std::size_t i=0;i<token.consumedUnits;++i)\n'
         b'                    destination[result.written+i]=text.units[offset+i];\n'
         b'                result.written+=token.consumedUnits;offset+=token.consumedUnits;\n'
         b'                continue;\n'
         b'            }\n'),
    ],
}
PATCHES["LayoutCoreUtil"]["prefix"] = b"#include <cstdio>\n" + PATCHES["LayoutCoreUtil"].get("prefix", b"")
# Un refus n'est plus silencieux : trace du statut (le texte reste vide sous PETARI_DIAG_PLACEMENT, comme avant).
PATCHES["LayoutCoreUtil"]["edits"].append((
    b'                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok&&std::getenv("PETARI_DIAG_PLACEMENT")){buffer[0]=0;',
    b'                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok)std::fprintf(stderr,"[v1-info] texte refuse par Replace, statut %u, boite %s\\n",unsigned(result.status),pTextBox->mName);\n'
    b'                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok&&std::getenv("PETARI_DIAG_PLACEMENT")){buffer[0]=0;'))

# Fenêtre vide, deuxième cas (vu chez Nicolas, V1 c184, 7 novembre : InformationObserverInvincible, téléporteur, journal
# claude-run/partie-v1-20261107-174316 : « texte refuse par Replace, statut 2 » = UnsupportedTag).
# Le message contient une balise groupe 5, balise 0, paramètre 00 CD (lu dans SystemMessage.arc) ; même balise dans
# Bee, Cloud, Fire, Hopper, Rock, Teresa. DOL (claude-transfo/rea/info5/) :
#  - groupe 5 -> exeLocalizeGroup (0x8048CCF0) : balise 0 -> exeLocalizeGroupPlayerName(dst, getParam8(0)), sinon rien écrit ;
#  - exeLocalizeGroupPlayerName (0x8048CD50) : label « System_PlayerName0%02d » (Luigi : « System_PlayerName1%02d »),
#    message direct, copié avec sa longueur ; renvoie la longueur (Replace avance d'autant).
#  - « System_PlayerName000 » = « Mario » dans SystemMessage.arc.
# Groupe 9 (0x8048CE00, change de police) : toujours refusé, aucune fenêtre d'information ne l'utilise.
PATCHES["NativePictureReplace"]["prefix"] = (b"#include <cstddef>\n#include <cstdint>\n"
    b"const std::uint16_t* v1NomJoueur(unsigned index, bool luigi, std::size_t& longueur);\n")
PATCHES["NativePictureReplace"]["edits"].append((
    b'            if(token.tag.getGroup()==5||token.tag.getGroup()==9){result.status=MsbtStatus::UnsupportedTag;return result;}\n',
    b'            if(token.tag.getGroup()==5) {\n'
    b'                std::size_t n=0;const std::uint16_t* nom=nullptr;\n'
    b'                if(token.tag.getTag()==0) {\n'
    b'                    std::uint8_t index=0;\n'
    b'                    if(token.tag.getParam8(0,index)!=Status::Ok){result.status=MsbtStatus::UnsupportedTag;return result;}\n'
    b'                    nom=v1NomJoueur(index,query?query(user):false,n);\n'
    b'                    if(!nom){result.status=MsbtStatus::UnsupportedTag;return result;}\n'
    b'                }\n'
    b'                if(capacity-result.written<=n){result.status=MsbtStatus::Capacity;return result;}\n'
    b'                for(std::size_t i=0;i<n;++i)destination[result.written+i]=nom[i];\n'
    b'                result.written+=n;offset+=token.consumedUnits;\n'
    b'                continue;\n'
    b'            }\n'
    b'            if(token.tag.getGroup()==9){result.status=MsbtStatus::UnsupportedTag;return result;}\n'))

_ANCRE_LCU = b'#include <revolution/mtx.h>\n'
PATCHES["LayoutCoreUtil"]["edits"].append((_ANCRE_LCU, _ANCRE_LCU +
    b'const std::uint16_t* v1NomJoueur(unsigned index, bool luigi, std::size_t& longueur) {\n'
    b'    char label[40];std::snprintf(label,sizeof label,"System_PlayerName%u%02u",luigi?1u:0u,index);\n'
    b'    const PetariChar16* m=MR::getGameMessageDirect(label);\n'
    b'    if(!m)m=MR::getSystemMessageDirect(label);\n'
    b'    longueur=0;\n'
    b'    if(!m){std::fprintf(stderr,"[v1-info] nom du joueur %s introuvable\\n",label);return nullptr;}\n'
    b'    const std::uint16_t* u=reinterpret_cast<const std::uint16_t*>(m);\n'
    b'    std::size_t borne=32;galaxy2::message::Text t{};\n'
    b'    if(PetariNative::resolveMessageText(u,t)&&t.unitCount<borne)borne=t.unitCount;\n'
    b'    while(longueur<borne&&u[longueur]!=0&&u[longueur]!=0x0e)++longueur;\n'
    b'    std::fprintf(stderr,"[v1-info] nom du joueur %s : %u unites\\n",label,unsigned(longueur));\n'
    b'    return u;\n'
    b'}\n'))

# Aide de test (PETARI_V1_INFO_INV=IMAGE) : à l'image IMAGE du niveau, ouvre la fenêtre de l'étoile d'invincibilité
# (InformationObserverFunction::explainInvincible, comme le ramassage de l'étoile).
PATCHES["NativeMarioFixture"]["prefix"] = b"namespace InformationObserverFunction { void explainInvincible(); }\n" + PATCHES["NativeMarioFixture"]["prefix"].replace(_ANCRE,
    _ANCRE +
    b'    if(const char* inv=std::getenv("PETARI_V1_INFO_INV")){if(tick==std::strtoull(inv,nullptr,10)){'
    b'std::fprintf(stderr,"[v1-info] essai explainInvincible image=%llu\\n",tick);InformationObserverFunction::explainInvincible();}}\n')
