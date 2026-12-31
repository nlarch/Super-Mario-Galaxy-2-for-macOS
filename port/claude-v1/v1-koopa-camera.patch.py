# Prologue, démo « ピーチ誘拐 » (10 novembre 2026, bogue de Nicolas sur p4w : Bowser là d'emblée, sans arrivée, et on ne le voit
# pas parler). A charger juste après claude-transfo/prologue-koopa.patch.py. Ne modifie aucun fichier livré ; n'ajoute que des
# edits à PATCHES["MeetKoopaDemoObj"] (source livrée MeetKoopaDemoObj-p4.src.cpp).
# Preuve (DOL) : l'init 0x8013EFD0 inscrit Bowser par 0x800209B0, pas par 0x8001F530 comme la main, Peach et Tico.
# 0x800209B0 = inscription à la démo (0x80136480) puis 0x801391E0 -> 0x80138030 : contrôleur d'animation de démo « pour la scène »
# (initForScene : animation ET caméra « DemoMeetKoopa.canm » de l'archive DemoKoopa, 0x80138030 met +0x38 et +0x3C à 0).
# 0x8001F530 -> 0x80137FB0 = contrôleur « pour l'acteur » (animation seule). Le port inscrivait Bowser comme les autres :
# pas de caméra de démo. Journal p4w (partie-prologue-20261110-004602) : caméra figée en 172911,10939,109192 pendant toute la démo.
# Archive DemoKoopa : DemoMeetKoopa.bck (1930 images ; racine de y 7783 à 308 en 25 images = Bowser qui tombe du ciel, puis
# départ à partir de l'image 1351), .btp, .bva et .canm (caméra de la démo).
_K = PATCHES["MeetKoopaDemoObj"]
_K["edits"] += [
    (b'    mKoopa = creerModele("\\203\\146\\203\\202\\227\\160\\203\\116\\203\\142\\203\\160", "DemoKoopa", nullptr, rIter);',
     b'    {   // 0x800209B0 : Bowser inscrit avec animation et camera de demo (DemoMeetKoopa.bck et .canm)\n'
     b'        V1DemoModel* k = new V1DemoModel("\\203\\146\\203\\202\\227\\160\\203\\116\\203\\142\\203\\160", "DemoKoopa", nullptr);\n'
     b'        k->initWithoutIter();\n'
     b'        k->mPosition.set(mPosition);\n'
     b'        MR::registerDemoCast(k, cDemo, rIter);\n'
     b'        const bool cam = DemoFunction::tryCreateDemoTalkAnimCtrlForSceneDirect(k, cDemo, rIter, "DemoMeetKoopa", nullptr, 0, 0);\n'
     b'        std::fprintf(stderr, "[v1-koopa] Bowser inscrit a la demo avec sa camera (DemoMeetKoopa.canm) : %s\\n", cam ? "oui" : "non");\n'
     b'        mKoopa = k;\n'
     b'    }'),
]
