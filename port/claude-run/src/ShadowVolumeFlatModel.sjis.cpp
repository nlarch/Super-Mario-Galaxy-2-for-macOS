#include <cstdio>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/LiveActor/ShadowVolumeFlatModel.cpp"
#include "Game/LiveActor/ShadowVolumeFlatModel.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/ModelUtil.hpp"
#include "Game/Util/MtxUtil.hpp"
#include <JSystem/J3DGraphAnimator/J3DJoint.hpp>
#include <JSystem/J3DGraphAnimator/J3DModelData.hpp>

ShadowVolumeFlatModel::ShadowVolumeFlatModel(const char* pModelName)
    : ShadowVolumeModel("\224\302\217\363\203\126\203\203\203\150\203\105\203\173\203\212\203\205\201\133\203\200\225\140\211\346"), mBaseMtx(), mRootDrawMtxIndex(-1), mDropDrawMtxIndex(-1) {
    initVolumeModel(pModelName);
    initJointDrawMtxResister();
}

ShadowVolumeFlatModel::ShadowVolumeFlatModel()
    : ShadowVolumeModel("\224\302\217\363\203\126\203\203\203\150\203\105\203\173\203\212\203\205\201\133\203\200\225\140\211\346"), mBaseMtx(), mRootDrawMtxIndex(-1), mDropDrawMtxIndex(-1) {
}

void ShadowVolumeFlatModel::setBaseMatrixPtr(MtxPtr pMtx) {
    mBaseMtx = pMtx;
}

void ShadowVolumeFlatModel::initModel(const char* pModelName) {
    initVolumeModel(pModelName);
    initJointDrawMtxResister();
}

void ShadowVolumeFlatModel::initJointDrawMtxResister() {
    J3DJoint* root = mModelData->getJointTree().getRootNode();
    u16 rootIndex = root->getJntNo();
    u16 dropIndex = root->getChild()->getJntNo();
    mRootDrawMtxIndex = MR::findPosNrmMtxIndexFromModel(mModelData, rootIndex);
    mDropDrawMtxIndex = MR::findPosNrmMtxIndexFromModel(mModelData, dropIndex);
}

void ShadowVolumeFlatModel::draw() const {
    if (getController()->isDraw()) {
        loadModelDrawMtx();
        if (!mBaseMtx) return;
        ShadowVolumeDrawer::draw();
    }
}

void ShadowVolumeFlatModel::loadModelDrawMtx() const {
    ShadowController* controller = getController();
    if (!mBaseMtx && controller) {
        MtxPtr m = controller->_18 ? controller->_18 : (controller->getHost() ? controller->getHost()->getBaseMtx() : nullptr);
        const_cast<ShadowVolumeFlatModel*>(this)->mBaseMtx = m;
        if (m && controller->getHost()) { const TVec3f& p = controller->getHost()->mPosition; float dx = m[0][3]-p.x, dy = m[1][3]-p.y, dz = m[2][3]-p.z;
            std::fprintf(stderr,"[diag-shadow] matrice du controleur: %s ecart=%.0f\n", controller->getHost()->mName, __builtin_sqrtf(dx*dx+dy*dy+dz*dz)); }
    }
    if (!mBaseMtx) {
        static int seen=0;
        if (seen++<12) std::fprintf(stderr,"[diag-shadow] sans matrice: %s\n",controller&&controller->getHost()?controller->getHost()->mName:"?");
        return;
    }
    TPos3f rootMtx;
    TPos3f dropMtx;
    TVec3f displacement;
    controller->getDropDir(&displacement);
    displacement.scale(calcBaseDropLength());
    calcRootJoint(&rootMtx, displacement);
    if (controller->isFollowHostScale()) {
        MR::preScaleMtx(rootMtx, controller->getHost()->mScale);
    }

    PSMTXConcat(MR::getCameraViewMtx(), rootMtx, rootMtx);
    GXLoadPosMtxImm(rootMtx, mRootDrawMtxIndex);
    calcDropJoint(&dropMtx, displacement);
    if (controller->isFollowHostScale()) {
        MR::preScaleMtx(dropMtx, controller->getHost()->mScale);
    }

    PSMTXConcat(MR::getCameraViewMtx(), dropMtx, dropMtx);
    GXLoadPosMtxImm(dropMtx, mDropDrawMtxIndex);
}

void ShadowVolumeFlatModel::calcRootJoint(TPos3f* pMtx, const TVec3f& rDisplacement) const {
    pMtx->set(mBaseMtx);
    TVec3f up(mBaseMtx[0][1], mBaseMtx[1][1], mBaseMtx[2][1]);
    if (up.dot(rDisplacement) >= 0.0f) {
        MR::addTransMtx(*pMtx, rDisplacement);
    }
}

void ShadowVolumeFlatModel::calcDropJoint(TPos3f* pMtx, const TVec3f& rDisplacement) const {
    pMtx->set(mBaseMtx);
    TVec3f up(mBaseMtx[0][1], mBaseMtx[1][1], mBaseMtx[2][1]);
    if (up.dot(rDisplacement) < 0.0f) {
        MR::addTransMtx(*pMtx, rDisplacement);
    }
}

ShadowVolumeFlatModel::~ShadowVolumeFlatModel() {
}
