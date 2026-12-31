#pragma once
class LiveActor;
class MarioActor;
namespace NativeOriginalStageComposition {
struct EarthenPipeSceneBinding;
// Initializing record identity only. No actor/Fixture/Mario dereference.
bool sourceCloudTunnelInitBorrowCurrent(const LiveActor*,const EarthenPipeSceneBinding&);
}
namespace NativeMarioFixture {
// Momentary genuine actor borrow after physical Mario.init2 returned.
// No Avatar publication and no lifetime transfer.
const MarioActor& requireSourceCloudTunnelInitMario(const LiveActor*,const NativeOriginalStageComposition::EarthenPipeSceneBinding&);
}
