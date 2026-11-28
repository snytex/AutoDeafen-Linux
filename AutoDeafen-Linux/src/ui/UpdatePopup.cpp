#include "UpdatePopup.hpp"

#include <new>

namespace autodeafen::ui {

    UpdatePopup* UpdatePopup::create(std::string current, std::string latest) {
        auto ret = new (std::nothrow) UpdatePopup();
        if (!ret)
            return nullptr;

        ret->m_current = std::move(current);
        ret->m_latest  = std::move(latest);

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool UpdatePopup::init() {
        if (!Popup::init(240.f, 160.f, "GJ_square02.png"))
            return false;

        this->setTitle("Update available!");

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        m_mainLayer->addChild(menu);

        auto header = CCLabelBMFont::create("AutoDeafen", "goldFont.fnt");
        header->setAnchorPoint({0.5f, 0.5f});
        header->setPosition({m_size.width / 2, m_size.height + 5.f});
        m_mainLayer->addChild(header);

        auto downloadSprite = ButtonSprite::create("Download");
        auto downloadBtn = CCMenuItemSpriteExtra::create(downloadSprite, this, menu_selector(UpdatePopup::onDownload));
        downloadBtn->setPosition(m_size.width / 2, m_size.height / 2 + 10.f);
        menu->addChild(downloadBtn);

        auto versionText  = fmt::format("v{} -> v{}", m_current, m_latest);
        auto versionLabel = CCLabelBMFont::create(versionText.c_str(), "chatFont.fnt");
        versionLabel->setScale(0.6f);
        versionLabel->setPosition(m_size.width / 2, m_size.height / 2 - 25.f);
        versionLabel->setColor({200, 200, 200});
        m_mainLayer->addChild(versionLabel);

        return true;
    }

    void UpdatePopup::onDownload(CCObject*) {
        geode::utils::web::openLinkInBrowser("https://github.com/snytex/AutoDeafen-Linux");
    }

} // namespace autodeafen::ui
