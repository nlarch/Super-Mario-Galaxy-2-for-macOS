#pragma once
class MarioActor;
namespace NativeMarioFixture {
// Read-only: exact actor init2 returned, real controller start returned, control called.
bool inputReady(const MarioActor* actor, unsigned long long* controlCalls);
}
