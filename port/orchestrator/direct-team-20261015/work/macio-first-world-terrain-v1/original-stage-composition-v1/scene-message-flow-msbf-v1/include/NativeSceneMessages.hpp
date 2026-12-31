#pragma once
#include <cstdint>
class MessageHolder;
class TalkMessageInfo;
namespace NativeSceneMessages {
class File;
struct SceneToken { MessageHolder* owner = nullptr; std::uint64_t epoch = 0; };
// A real scene-message lifetime token, not GameScene generation or app time.
struct Binding { const File* file = nullptr; std::uint64_t epoch = 0; };
enum class Status : std::uint8_t {
    Ok, NotInitialized, InvalidArgument, MissingArchive, MissingMessage,
    MissingText, MissingAttribute, MalformedFlow, UnsupportedFlow, StaleBinding, UnsupportedFile
};
// Invoked at the native MessageHolder scene lifecycle, never Common preflight.
Status initialize(MessageHolder&);
void destroy(MessageHolder&);
Status sceneToken(MessageHolder&, SceneToken&);
// Idempotent for an already invalidated matching token; refuses a stale epoch.
Status invalidate(const SceneToken&);
// Stages the actual file+epoch and TalkInfo only after all checks succeed.
// A found FEN entry is UnsupportedFlow in this direct-only first admission.
Status selectDirect(MessageHolder&, std::int32_t zone, const char* label,
                    Binding&, TalkMessageInfo&);
Status validate(const MessageHolder&, const Binding&);
Status readDirect(const MessageHolder&, const Binding&, const char* label,
                  TalkMessageInfo&);
const char* statusName(Status);
}
