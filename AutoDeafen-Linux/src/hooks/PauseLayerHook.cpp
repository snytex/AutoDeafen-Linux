#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

#include "../core/State.hpp"
#include "../deafen/DeafenController.hpp"
#include "../ui/ConfigPopup.hpp"

using namespace geode::prelude;
using namespace autodeafen;

class $modify(AutoDeafenPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::get()->getWinSize();

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_musicOffBtn_001.png");
        sprite->setScale(0.8f);

        auto btn = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(AutoDeafenPauseLayer::onOpenAutoDeafen));

        auto menu = CCMenu::create();
        menu->setID("autodeafen-menu"_spr);
        menu->addChild(btn);
        menu->setPosition({winSize.width * 0.937f, winSize.height * 0.68f});
        this->addChild(menu, 10);
    }

    void onOpenAutoDeafen(CCObject*) { ui::ConfigPopup::open(); }

    void onResume(CCObject* sender) {
        if (!state().configOpen)
            PauseLayer::onResume(sender);
    }

    void onRestart(CCObject* sender) {
        if (state().configOpen)
            return;
        bool wasDeafened = state().attempt.deafened;
        PauseLayer::onRestart(sender);
        if (wasDeafened)
            controller::undeafen();
    }

    void onRestartFull(CCObject* sender) {
        if (state().configOpen)
            return;
        bool wasDeafened = state().attempt.deafened;
        PauseLayer::onRestartFull(sender);
        if (wasDeafened)
            controller::undeafen();
    }

    void onQuit(CCObject* sender) {
        if (!state().configOpen)
            PauseLayer::onQuit(sender);
    }

    void onPracticeMode(CCObject* sender) {
        if (!state().configOpen)
            PauseLayer::onPracticeMode(sender);
    }

    // Why the fuck are we just removing onSettings now???
    void onNormalMode(CCObject* sender) {
        if (!state().configOpen)
            PauseLayer::onNormalMode(sender);
    }

    void onSideButtonPressed(CCObject* sender) {
        if (!state().configOpen)
            PauseLayer::onSideButtonPressed(sender);
    }
};
