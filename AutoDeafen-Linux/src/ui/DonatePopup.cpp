#include "DonatePopup.hpp"

namespace autodeafen::ui {
    namespace {

        constexpr auto KofiUrl      = "https://ko-fi.com/snytex";
        constexpr auto DismissedKey = "kofi-dismissed";

        bool isDismissed() {
            return Mod::get()->getSavedValue<bool>(DismissedKey, false);
        }

        void setDismissed() {
            Mod::get()->setSavedValue<bool>(DismissedKey, true);
        }

    } // namespace

    void DonatePopup::showIfNeeded() {
        if (isDismissed())
            return;
        if (auto popup = create())
            popup->show();
    }

    DonatePopup* DonatePopup::create() {
        auto ret = new DonatePopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool DonatePopup::init() {
        if (!Popup::init(290.f, 240.f, "GJ_square02.png"))
            return false;

        float const W  = m_size.width;
        float const H  = m_size.height;
        float const cx = W / 2.f;

        this->setTitle("Enjoying AutoDeafen?");

        auto text = CCLabelBMFont::create(
            "Thanks for using AutoDeafen!\n"
            "If you appreciate my work, you can\n"
            "support me on Ko-fi. Totally optional!",
            "chatFont.fnt"
        );
        text->setAlignment(kCCTextAlignmentCenter);
        text->setScale(0.7f);
        text->setPosition(ccp(cx, H - 72.f));
        m_mainLayer->addChild(text);

        auto makeButton = [](char const* caption, char const* texture) {
            return ButtonSprite::create(caption, 180, 0, 0.55f, false, "bigFont.fnt", texture, 28.f);
        };

        auto kofiBtn = CCMenuItemSpriteExtra::create(
            makeButton("Copy Ko-fi link", "GJ_button_01.png"),
            this,
            menu_selector(DonatePopup::onKofi)
        );
        kofiBtn->setPosition(ccp(cx, 100.f));

        auto closeBtn = CCMenuItemSpriteExtra::create(
            makeButton("Close", "GJ_button_04.png"),
            this,
            menu_selector(DonatePopup::onCloseButton)
        );
        closeBtn->setPosition(ccp(cx, 62.f));

        auto neverBtn = CCMenuItemSpriteExtra::create(
            makeButton("Don't show again", "GJ_button_06.png"),
            this,
            menu_selector(DonatePopup::onNeverAgain)
        );
        neverBtn->setPosition(ccp(cx, 24.f));

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        menu->addChild(kofiBtn);
        menu->addChild(closeBtn);
        menu->addChild(neverBtn);
        m_mainLayer->addChild(menu);

        return true;
    }

    void DonatePopup::onKofi(CCObject* sender) {
        if (geode::utils::clipboard::write(KofiUrl)) {
            Notification::create("Ko-fi link copied to clipboard!", NotificationIcon::Success)->show();
        } else {
            Notification::create("Couldn't copy the link: https://ko-fi.com/snytex", NotificationIcon::Error)->show();
        }

        setDismissed();
        this->onClose(sender);
    }

    void DonatePopup::onNeverAgain(CCObject* sender) {
        setDismissed();
        this->onClose(sender);
    }

    void DonatePopup::onCloseButton(CCObject* sender) {
        this->onClose(sender);
    }

} // namespace autodeafen::ui
