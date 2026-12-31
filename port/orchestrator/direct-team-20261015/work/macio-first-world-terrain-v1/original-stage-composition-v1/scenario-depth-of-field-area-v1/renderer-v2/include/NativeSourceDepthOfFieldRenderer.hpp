#pragma once
class AreaObj;
class DepthOfFieldBlur;
class ImageEffectResource;
class JUTTexture;
class ResourceHolder;
namespace NativeOriginalStageComposition {
enum class SourceDofRendererStage : unsigned { Empty, Permitted, Constructing, Ready };
// Actual source extensions attached to the real native resource/blur in the existing scene Context.
// No SDK layout change, foreign object, new SceneObj, heap owner or global registry.
struct SourceDofRendererRecord {
    const AreaObj* area = nullptr;
    DepthOfFieldBlur* blur = nullptr;
    ImageEffectResource* resource = nullptr;
    JUTTexture* depthCopy = nullptr;
    JUTTexture** gradients = nullptr;
    ResourceHolder* gradientsArchive = nullptr;
    unsigned gradientCount = 0;
    int gradientIndex = -1;
    SourceDofRendererStage stage = SourceDofRendererStage::Empty;
};
void beginSourceDepthOfFieldRendererCreation(const AreaObj&);
void finishSourceDepthOfFieldRendererCreation(const AreaObj&);
// Construction-only mutable access; identity/scene/thread/generation/epoch fenced before SDK borrow.
SourceDofRendererRecord& requireSourceDepthOfFieldRendererConstruction(DepthOfFieldBlur&);
SourceDofRendererRecord& requireSourceDepthOfFieldResourceConstruction(ImageEffectResource&);
// Ready access validates the real scene slot and area authority before any native renderer borrow.
const SourceDofRendererRecord& currentSourceDepthOfFieldRenderer();
const SourceDofRendererRecord& requireSourceDepthOfFieldRendererCurrent(const DepthOfFieldBlur*);
void setSourceDepthOfFieldGradientIndex(const AreaObj&, int);
// Root renderer implementation; invoked by the actual native Resource::createDOFTexture.
void initializeSourceDepthOfFieldResources(ImageEffectResource&);
}
