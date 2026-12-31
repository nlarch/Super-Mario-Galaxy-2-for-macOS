# Piece d'un ennemi (Kuribo ecrase, Takobo...) ramassee sans son, retour de Nicolas sur c174.
# En mode diagnostic, Coin.o n'est pas recompile : le Coin lie envoie le ramassage d'une piece du pool
# (piece nee d'un ennemi, pas placee) a NativeCompositionCoinPool::getCoin. Son raccourci PETARI_DIAG_PLACEMENT
# comptait la piece et la tuait sans jouer SE_SY_COIN, alors que le chemin du jeu le joue (ActionSound Coin/SyCoin,
# type systeme : SE_SY_COIN, comme Coin::noticeGetCoin pour les pieces placees).
PATCHES["NativeCompositionCoinPool"]["prefix"] = PATCHES["NativeCompositionCoinPool"].get("prefix", b"") + \
    b"class JAISoundHandle;\nnamespace MR { JAISoundHandle* startSystemSE(const char*, int, int); }\n"
PATCHES["NativeCompositionCoinPool"]["edits"].append((
    b"{if(!coin.isNerve(&got)){coin.setNerve(&got);MR::incCoin(1);coin.makeActorDead();}return true;}",
    b"{if(!coin.isNerve(&got)){coin.setNerve(&got);MR::incCoin(1);MR::startSystemSE(\"SE_SY_COIN\",-1,-1);coin.makeActorDead();}return true;}"))
