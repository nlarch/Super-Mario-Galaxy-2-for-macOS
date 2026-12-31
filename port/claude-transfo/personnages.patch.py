# V1 étape 8, lot C : personnages du vaisseau au scénario 2. Sous PETARI_V1 seulement.
# À exécuter depuis patches.py après claude-transfo/dialogues.patch.py :
#   exec(open(str(BASE/"claude-transfo/personnages.patch.py"),encoding="utf-8").read())
# Une classe Mac commune (PnjVaisseau.src.cpp) réglée par type d'après les init du DOL ; détail et limites : claude-transfo/rapport.md.
PATCHES["PnjVaisseau"] = {"source": BASE / "claude-transfo/PnjVaisseau.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"".join(b"NameObj* createV1Pnj%d(const char*);\n" % i for i in range(10))
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1")) {\n'
    b'                static const Name2CreateFunc v1Pnj[] = {\n'
    b'                    {"KinopioBank", createV1Pnj0, "Kinopio"}, {"KinopioPostman", createV1Pnj1, "Kinopio"},\n'
    b'                    {"LuigiTalkNpc", createV1Pnj2, "LuigiNPC"}, {"Pichan", createV1Pnj3, "Pichan"},\n'
    b'                    {"Moc", createV1Pnj4, "Moc"}, {"CareTakerHunter", createV1Pnj5, "CareTakerHunter"},\n'
    b'                    {"BombHeiRed", createV1Pnj6, "BombHeiRed"}, {"TicoFatStarPiece", createV1Pnj7, "TicoFatStarPiece"},\n'
    b'                    {"TicoShopDice", createV1Pnj8, "TicoShopDice"}, {"StarListBoard", createV1Pnj9, "StarListBoard"},\n'
    b'                };\n'
    b'                for (const Name2CreateFunc& e : v1Pnj) if (MR::isEqualString(pName, e.mName)) return &e;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
