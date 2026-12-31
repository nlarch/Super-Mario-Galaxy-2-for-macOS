#include "Game/Screen/ImageEffectResource.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeSourceDepthOfFieldRenderer.hpp"
#include "Game/System/ResourceHolder.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <cstdio>
#include "Game/Util/MemoryUtil.hpp"
#include <JSystem/JKernel/JKRSolidHeap.hpp>
#include <JSystem/JUtility/JUTTexture.hpp>
#include <JSystem/JUtility/JUTVideo.hpp>

ImageEffectResource::ImageEffectResource()
    : _0(nullptr), _4(nullptr), _8(nullptr), _C(nullptr), _10(nullptr), _14(nullptr), _18(nullptr), _1C(nullptr), _20(nullptr) {
}

void ImageEffectResource::createBloomTexture() {
    if (_0 == nullptr) {
        _0 = createTexture(1.0f, GX_TF_RGBA8);
    }

    if (_4 == nullptr) {
        _4 = createTexture(0.5f, GX_TF_RGB565);
    }

    if (_C == nullptr) {
        _C = createTexture(0.25f, GX_TF_RGB565);
    }

    if (_10 == nullptr) {
        _10 = createTexture(0.25f, GX_TF_RGB565);
    }

    if (_14 == nullptr) {
        _14 = createTexture(0.125f, GX_TF_RGB565);
    }

    if (_18 == nullptr) {
        _18 = createTexture(0.125f, GX_TF_RGB565);
    }

    if (_1C == nullptr) {
        _1C = createTexture(0.25f, GX_TF_I8);
    }

    if (_20 == nullptr) {
        _20 = createTexture(0.25f, GX_TF_RGB565);
    }
}

void ImageEffectResource::createBlurTexture() {
    if (_0 == nullptr) {
        _0 = createTexture(1.0f, GX_TF_RGBA8);
    }

    if (_8 == nullptr) {
        _8 = createTexture(0.5f, GX_TF_I8);
    }
}

void ImageEffectResource::createDOFTexture() {
    if (NativeOriginalStageComposition::requested()) {
        NativeOriginalStageComposition::initializeSourceDepthOfFieldResources(*this);
        return;
    }
    if (_0 == nullptr) {
        _0 = createTexture(1.0f, GX_TF_RGBA8);
    }

    if (_4 == nullptr) {
        _4 = createTexture(0.5f, GX_TF_RGB565);
    }

    if (_C == nullptr) {
        _C = createTexture(0.25f, GX_TF_RGB565);
    }

    if (_10 == nullptr) {
        _10 = createTexture(0.25f, GX_TF_RGB565);
    }

    if (_8 == nullptr) {
        _8 = createTexture(0.5f, GX_TF_I8);
    }
}

JUTTexture* ImageEffectResource::createTexture(f32 scale, GXTexFmt format) {
    JUTTexture* pTexture;

    MR::CurrentHeapRestorer heapRestorer(MR::getSceneHeapGDDR3());

    pTexture = new JUTTexture(scale * (s32)JUTVideo::getManager()->getRenderMode()->fbWidth,
                              scale * (s32)JUTVideo::getManager()->getRenderMode()->efbHeight, format);
    pTexture->mWrapS = GX_CLAMP;
    pTexture->mWrapT = GX_CLAMP;
    pTexture->mMinType = GX_LINEAR;
    pTexture->mMagType = GX_LINEAR;

    return pTexture;
}
namespace NativeOriginalStageComposition {
void initializeSourceDepthOfFieldResources(ImageEffectResource& resource) {
    auto& source = requireSourceDepthOfFieldResourceConstruction(resource);
    {MR::CurrentHeapRestorer sourceSceneHeapTextures(MR::getSceneHeapGDDR3());
    // The Context guard has authenticated the actual IslandFleetGalaxy root.
    // Source constructor chooses RGBA8 here; AndoYoshiStage remains a separate profile.
    auto color = [&](JUTTexture*& texture, f32 scale, GXTexFmt format) {
        if (!texture) {
            texture = resource.createTexture(scale, format);
            if (!texture)
                OSPanic(__FILE__, __LINE__, "DOF source color allocation failed");
            texture->init();
        }
        if (texture->getFormat() != format)
            OSPanic(__FILE__, __LINE__, "DOF source color format differs from its actual resource");
    };
    color(resource._0, 1.0f, GX_TF_RGBA8);
    color(resource._4, 0.5f, GX_TF_RGB565);
    color(resource._C, 0.25f, GX_TF_RGB565);
    color(resource._10, 0.25f, GX_TF_RGB565);
    if (!source.depthCopy) {
        source.depthCopy = resource.createTexture(1.0f, GX_TF_IA8);
        if (!source.depthCopy)
            OSPanic(__FILE__, __LINE__, "DOF source full depth allocation failed");
        source.depthCopy->mMinType = GX_NEAR;
        source.depthCopy->mMagType = GX_NEAR;
        source.depthCopy->init();
    }
    }
    const bool needPostFog = !source.gradientsArchive;
    if (needPostFog) source.gradientsArchive = MR::createAndAddResourceHolder("PostFog.arc");
    MR::CurrentHeapRestorer sourceSceneHeap(MR::getSceneHeapGDDR3());
    if (needPostFog) {
        if (!source.gradientsArchive || !source.gradientsArchive->mFileInfoTable)
            OSPanic(__FILE__, __LINE__, "DOF source PostFog holder is missing");
        unsigned count = 0;
        while (MR::isExistFileInArc(source.gradientsArchive, "GradType%d.bti", count))
            ++count;
        if (count != 6)
            OSPanic(__FILE__, __LINE__, "DOF original PostFog gradient inventory differs");
        source.gradients = new JUTTexture*[count]();
        if (!source.gradients)
            OSPanic(__FILE__, __LINE__, "DOF source gradient table allocation failed");
        source.gradientCount = count;
        for (unsigned i = 0; i < count; ++i) {
            char name[256];
            std::snprintf(name, sizeof(name), "GradType%u.bti", i);
            const auto* image = static_cast<const ResTIMG*>(source.gradientsArchive->mFileInfoTable->getRes(name));
            if (!image || image->mFormat != GX_TF_I8 || image->mWidth != 128 || image->mHeight != 1)
                OSPanic(__FILE__, __LINE__, "DOF actual normalized PostFog gradient header differs");
            auto* texture = new JUTTexture(image, 0);
            if (!texture)
                OSPanic(__FILE__, __LINE__, "DOF source gradient allocation failed");
            texture->setCaptureFlag(false);
            texture->mWrapS = GX_CLAMP;
            texture->mWrapT = GX_CLAMP;
            texture->mMinType = GX_LINEAR;
            texture->mMagType = GX_LINEAR;
            texture->init();
            source.gradients[i] = texture;
        }
    }
}
}
