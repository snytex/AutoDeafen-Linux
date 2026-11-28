#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include "../core/Config.hpp"
#include "../core/State.hpp"
#include "../deafen/DeafenController.hpp"
#include "../storage/LevelStore.hpp"

using namespace geode::prelude;
using namespace autodeafen;

class $modify(AutoDeafenPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects))
            return false;

        auto& s = state();
        controller::resetAttempt();
        s.isDeafened = false;

        int   id   = m_level->m_levelID.value();
        short kind = levelKindOf(level);
        if (kind == LevelKind::Local)
            id = m_level->m_M_ID;

        if (auto saved = store::find(id, kind)) {
            s.current = *saved;
            return true;
        }

        s.current = AutoDeafenLevel(
            config::enabledByDefault(),
            kind,
            id,
            config::defaultPercentage(),
            DefaultUndeafenPercentage
        );
        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        controller::resetAttempt();
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (!controller::isEnabledForMode(m_isPracticeMode))
            return;

        controller::onProgress(this->getCurrentPercentInt());
    }

    void levelComplete() {
        PlayLayer::levelComplete();
        controller::onAttemptEnded();
    }

    void onQuit() {
        PlayLayer::onQuit();

        controller::onAttemptEnded();

        auto& s = state();
        store::saveLevel(s.current);
        s.current    = AutoDeafenLevel();
        s.isDeafened = false;
    }
};
