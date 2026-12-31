# TalkDirector : _50 mis à zéro à la construction, comme dans le DOL (__ct__12TalkDirectorFPCc 0x80378F00 : octet 0x5C = 0).
# À exécuter depuis patches.py après claude-messages/messages.patch.py (par exemple juste après claude-pnj/pnj.patch.py) :
#   exec(open(str(BASE/"claude-pnj/talkdirector-50.patch.py"),encoding="utf-8").read())
# Défaut vu sur c188 (étape claude-pnj/etape-pnj13.sh) : parler à StarListBoard plante (SIGSEGV, TalkTextFormer::nextPage).
# Le flux StarListBoard000 n'a qu'un événement (type 1, argument 0) et aucun message. Avec _50 indéterminé, exeNext prend la branche
# « message suivant » : il réévalue l'événement puis ouvre un message d'index -1, sans texte. Avec _50 faux, exeNext termine la
# conversation (termTalk), comme dans le DOL (exeNext 0x8037A040).
# La liste d'étoiles elle-même (eventFunc__13StarListBoardFUl 0x8035F300 : ouverture du calque, attente de sa fermeture) n'est pas portée.
PATCHES["TalkDirector"]["edits"].append((
    b'mDemoType(), _58(), _59() {\n',
    b'mDemoType(), _50(false), _58(), _59() {\n'))
