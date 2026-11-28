#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "../update/UpdateChecker.hpp"

using namespace geode::prelude;

class $modify(AutoDeafenMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        static bool s_checked = false;
        if (!s_checked) {
            s_checked = true;
            autodeafen::update::checkForUpdates();
        }
        return true;
    }
};
