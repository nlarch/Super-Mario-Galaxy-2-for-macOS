# V1 étape 9, lot P3 : blocs 2D du livre (prologue). Sous PETARI_V1 seulement. À charger après v1-camera.patch.py.
# Lu dans la table des créateurs du DOL G2 (0x80649970, native/tools/diag/factory.py) :
#   StrongBlock2D -> SimpleMapObj, PunchBox2D -> PunchBox, CoinBlock2D -> ItemBlock (ce dernier non porté, voir plus bas).
# Sonde s2d-1 (p2r) : le sol de la page 2 est fait de 24 StrongBlock2D sans créateur ; Mario y tombe sans fin.
# StrongBlock2D : SimpleMapObj charge le modèle au nom de l'objet (StrongBlock2D.arc), comme dans le jeu.
# Approximation marquée : la classe G1 PunchBox charge le modèle fixe « PunchBox » (3D), pas PunchBox2D.arc ;
# l'aspect diffère, le comportement (casser) est celui de G1.
_ANC2D = b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'
_BLOCS = [(b"StrongBlock2D", b"SimpleMapObj", b"StrongBlock2D"),
          (b"PunchBox2D", b"PunchBox", b"PunchBox")]
# CoinBlock2D -> ItemBlock retiré (sonde s2d-2, v9t) : ItemBlock::init de G1 ne connaît pas ce nom, inscrit le bloc sans
# modèle et plante (SIGSEGV dans MR::getModelResName). Reste sans créateur, comme avant ; à porter avec le bloc G2.
_code = b""
for _n, _c, _a in _BLOCS:
    _code += (b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "' + _n + b'")) {\n'
              b'                static const Name2CreateFunc v1' + _n + b' = {"' + _n + b'", createNameObj< ' + _c + b' >, "' + _a + b'"};\n'
              b'                return &v1' + _n + b';\n'
              b'            }\n')
PATCHES["NameObjFactory"]["edits"].append((_ANC2D, _code + _ANC2D))
