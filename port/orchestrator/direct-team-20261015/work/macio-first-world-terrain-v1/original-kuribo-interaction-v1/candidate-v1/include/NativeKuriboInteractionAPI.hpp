#pragma once
namespace NativeOriginalKuribo { class Profile; }
namespace NativeKuriboInteraction {
class Context;
enum class Status { Configured=0,AlreadyConfigured,MissingResource,WrongOwner,WrongTables,WrongAudio };
Status prepare(NativeOriginalKuribo::Profile&);
void destroyContext(Context*);
}
