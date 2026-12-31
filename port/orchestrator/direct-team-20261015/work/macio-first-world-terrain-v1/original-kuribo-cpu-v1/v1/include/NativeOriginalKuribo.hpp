#pragma once
class Kuribo;
class MarioActor;
class StageDataHolder;
class JMapInfoIter;
namespace NativeOriginalKuribo {
class Profile;
enum class Status {
    Bound=0, InvalidPlacement, WrongSceneOwner, WrongAvatar,
    UnsupportedProfile, MissingResource, TableMismatch, UnexpectedComponent,
    AlreadyBound, AllocationFailure
};
// Game-thread only, after real factory construction and before virtual init.
// Generation is the caller's true scene epoch, never an actor-ready signal.
// root/mario must be the actual current scene owners, verified by the helper.
Status bindProfile(Kuribo&,const JMapInfoIter&,StageDataHolder& root,
                   MarioActor& mario,unsigned long long generation);
}
