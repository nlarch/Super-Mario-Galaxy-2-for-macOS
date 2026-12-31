# V1, pont transformé : la trace du vaisseau dit si Mario est au sol (critère de parcours-transfo.sh).
# Même modification que celle de claude-transfo/dialogues.patch.py, reprise ici pour livrer le pont sans les dialogues.
_A = b'std::fprintf(stderr,"[v1-vaisseau] image=%u mario=%.0f,%.0f,%.0f\\n",it,p.x,p.y,p.z);'
_B = b'std::fprintf(stderr,"[v1-vaisseau] image=%u mario=%.0f,%.0f,%.0f sol=%d\\n",it,p.x,p.y,p.z,int(MR::isOnGroundPlayer()));'
if not any(e[1] == _B for e in PATCHES["NativeMarioFixture"]["edits"] if len(e) > 1):
    PATCHES["NativeMarioFixture"]["edits"].append((_A, _B))
