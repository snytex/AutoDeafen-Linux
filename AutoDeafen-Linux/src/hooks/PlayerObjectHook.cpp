#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

#include "../deafen/DeafenController.hpp"

using namespace geode::prelude;
using namespace autodeafen;

class $modify(AutoDeafenPlayerObject, PlayerObject) {
    void playerDestroyed(bool p0) {
        auto playLayer = PlayLayer::get();

        if (playLayer && playLayer->m_level && this == playLayer->m_player1 && !playLayer->m_level->isPlatformer()
            && controller::isEnabledForMode(playLayer->m_isPracticeMode)) {
            controller::onDeath();
        }

        PlayerObject::playerDestroyed(p0);
    }
};
