# V1 étape 8, lot A : sol et décor du vaisseau (scénarios 1 et 2), même voie que l'étape 6.
# Créés en PlanetMap : modèle et collision de leur archive, sans comportement propre. Simplifié : les classes G2
# (table de créateurs du DOL 0x80649970) ne sont pas portées ; un type sans archive dans le disque reste absent.
_V1D = b'std::getenv("PETARI_V1")'
# ItemCollectionPlanet et LuckyRoomPlanet ont déjà un créateur (salles à part, ~1e5 unités du vaisseau) : non touchées.
_LOTA = [b"ItemCollectionPlanetWall", b"StumpObj",
         b"ItemRoomItemBase", b"MarioFaceFruitRellayParts", b"PoleTreeB"]
_bloc = b''
for _n in _LOTA:
    _bloc += (b'            if (' + _V1D + b' && MR::isEqualString(pName, "' + _n + b'")) {\n'
              b'                static const Name2CreateFunc v1' + _n + b' = {"' + _n + b'", createNameObj< PlanetMap >, "' + _n + b'"};\n'
              b'                return &v1' + _n + b';\n'
              b'            }\n')
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (' + _V1D + b' && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    _bloc + b'            if (' + _V1D + b' && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
