#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "../ui/DonatePopup.hpp"
#include "../update/UpdateChecker.hpp"

using namespace geode::prelude;

class $modify(AutoDeafenMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        static bool s_scheduled = false;
        if (!s_scheduled) {
            s_scheduled = true;
            // Wait until the menu is actually in the scene before showing popups.
            this->scheduleOnce(schedule_selector(AutoDeafenMenuLayer::showLaunchPopups), 0.5f);
        }
        return true;
    }

    void showLaunchPopups(float) {
        autodeafen::ui::DonatePopup::showIfNeeded();
        autodeafen::update::checkForUpdates();
    }
};
