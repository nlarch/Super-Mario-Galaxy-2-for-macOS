# V1 : ciel du livre du prologue. Sous PETARI_V1 seulement. À charger après v1-ciel.patch.py.
# Constaté : Blue2DSky n'a pas de créateur dans le port ([diag-nocreator] Blue2DSky, run etape-v9u-livre) ; le ciel de la page
# reste la couleur de fond (bleu uni). Le nom n'est pas dans le DOL : G2 le résout par ProductMapObjDataTable.bcsv
# (ObjectData/ProductMapObjDataTable.arc), ligne « Blue2DSky -> ProjectionMapSky ». Le port a déjà ProjectionMapSky.
_ANCL = b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'
PATCHES["NameObjFactory"]["edits"].append((_ANCL,
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "Blue2DSky")) {\n'
    b'                static const Name2CreateFunc v1Blue2DSky = {"Blue2DSky", createNameObj< ProjectionMapSky >, "Blue2DSky"};\n'
    b'                return &v1Blue2DSky;\n'
    b'            }\n' + _ANCL))
