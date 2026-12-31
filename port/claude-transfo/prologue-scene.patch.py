# Mise en scène de la rencontre du Luma (10 novembre 2026). A charger après prologue-livre.patch.py (et prologue-attente).
# DOL : TicoBaby::init (0x80367820) appelle 0x800209B0(this, iter, « ベビチコ出会い », « DemoMeetTicoBaby ») : inscription
# à la démo (0x80136480) puis DemoTalkAnimCtrl « pour la scène » (0x801391E0). Ce contrôleur (0x8013BAA0..0x8013C2xx) joue
# DemoMeetTicoBaby.bck/.bva sur le bébé Tico et DemoMeetTicoBaby.canm (caméra rapprochée, startAnimCameraTargetSelf) au pas
# de la démo, en pause avec elle. Le port n'inscrivait que l'acteur : ni animation ni caméra (vue de côté de la page).
# Source : TicoBaby-p5.src.cpp (copie de TicoBaby.src.cpp livré, qui reste intact).
PATCHES["TicoBaby"]["source"] = BASE / "claude-transfo/TicoBaby-p5.src.cpp"
