// Fonctions G2 absentes du code G1 lance sur Mac.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"

namespace MR {
    // 0x80016B10
    bool isMsgPlayerSpinAttackOrSupportTico(u32 msg) {
#ifdef PETARI_NATIVE
        return msg == 1;  // Enumeration G1 : 0x13 y vaut ACTMES_STAR_PIECE_GIFT_4, pas le Tico d'assistance
#else
        return msg == 1;
#endif
    }

    // 0x8001A540
    bool initUseStageSwitchReadA(LiveActor* pActor, const JMapInfoIter& rIter) {
        return useStageSwitchReadA(pActor, rIter);
    }

    // 0x8001A550
    bool initUseStageSwitchReadB(LiveActor* pActor, const JMapInfoIter& rIter) {
        return useStageSwitchReadB(pActor, rIter);
    }
}
