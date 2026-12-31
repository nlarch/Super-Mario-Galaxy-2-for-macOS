#include "Game/Util/DemoUtil.hpp"
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/Screen/ScenarioTitle.cpp"
#include "Game/Screen/ScenarioTitle.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/LayoutUtil.hpp"
#include "Game/Util/MessageUtil.hpp"
#include "Game/Util/ObjUtil.hpp"

namespace {
    NEW_NERVE(ScenarioTitleAppear, ScenarioTitle, Appear);
    NEW_NERVE(ScenarioTitleWait, ScenarioTitle, Wait);
    NEW_NERVE(ScenarioTitleEnd, ScenarioTitle, End);
};  // namespace

ScenarioTitle::ScenarioTitle() : LayoutActor("\203\126\203\151\203\212\203\111\226\274\225\134\216\246", true) {
}

void ScenarioTitle::init(const JMapInfoIter& rInfo) {
    initNerve(GET_NERVE_ANON(ScenarioTitleAppear));
    MR::connectToSceneLayout(this);
    initLayoutManager("StageTitle", 1);
    MR::registerDemoSimpleCastAll(this);
    kill();
}

void ScenarioTitle::start() {
    appear();
    setNerve(GET_NERVE_ANON(ScenarioTitleAppear));
}

void ScenarioTitle::end() {
    setNerve(GET_NERVE_ANON(ScenarioTitleEnd));
}

void ScenarioTitle::exeAppear() {
    if (MR::isFirstStep(this)) {
        MR::setTextBoxMessageRecursive(this, "Galaxy", MR::getCurrentGalaxyNameOnCurrentLanguage());
        MR::setTextBoxMessageRecursive(this, "Scenario", MR::getCurrentScenarioNameOnCurrentLanguage());
        MR::startAnim(this, "Appear", 0);
    }

    MR::setNerveAtAnimStopped(this, GET_NERVE_ANON(ScenarioTitleWait), 0);
}

void ScenarioTitle::exeWait() {
}

void ScenarioTitle::exeEnd() {
    if (MR::isFirstStep(this)) {
        MR::startAnim(this, "End", 0);
    }

    if (MR::isAnimStopped(this, 0)) {
        kill();
    }
}
