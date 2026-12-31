# Prologue, village : le ciel violet de l'attaque du château (10 novembre 2026, suite du bogue de Nicolas sur p4w).
# A charger après claude-village/livre/village-2.patch.py (ancre : l'entrée PeachCastleMeteor de NameObjFactory).
# Ne modifie aucun fichier livré ; n'ajoute qu'une entrée au créateur d'objets, sous PETARI_V1.
# Preuve : zone PeachCastleTown3DZone, objet « KoopaBackEffect » (l_id 90, SW_APPEAR 1020) sans créateur dans le port
# ([diag-nocreator] KoopaBackEffect). L'interrupteur 1020 est tenu allumé par SwitchSynchronizerReverse (1021 -> 1020) tant que
# 1021 est éteint, donc l'objet est là dès l'arrivée au village. Archive KoopaBackEffect.arc : modèle .bdl, .btk, .bck ;
# InitActor.bcsv : Executor MapObj, Model et Effect « KoopaBackEffect », Sound 4, Clipping FarMax, DemoSimpleCastAll.
# C'est donc un objet générique d'archive : SimpleMapObjFarMax du port (modèle, animations et effet du nom de l'objet,
# interrupteur d'apparition, découpage au plus loin).
_N = PATCHES["NameObjFactory"]
_N["edits"] += [
    (b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "PeachCastleMeteor")) {\n',
     b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "KoopaBackEffect")) {\n'
     b'                static const Name2CreateFunc v1KoopaBackEffect = {"KoopaBackEffect", createNameObj< SimpleMapObjFarMax >, "KoopaBackEffect"};\n'
     b'                return &v1KoopaBackEffect;\n'
     b'            }\n'
     b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "PeachCastleMeteor")) {\n'),
]
