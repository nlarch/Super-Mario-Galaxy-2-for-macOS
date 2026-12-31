#pragma once
namespace NativeMarioFixture {
// Explicit diagnostic routing: real Logo completion/preload leads to authored Game,
// not the full G2 FileSelect/Title transaction.
void requestStartupScene(const char* sceneName);
void notifyStartupSceneEnd();
}
