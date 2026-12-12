#include "ConfigPopup.hpp"

#include "../core/State.hpp"
#include "../deafen/DeafenController.hpp"
#include "../net/VencordClient.hpp"
#include "../storage/LevelStore.hpp"

#include <algorithm>
#include <cmath>

namespace autodeafen::ui {

namespace {
    std::string formatPercent(float value) {
        auto text = fmt::format("{:.2f}", value);
        text.erase(text.find_last_not_of('0') + 1);
        if (text.back() == '.')
            text.pop_back();
        return text;
    }
}

void ConfigPopup::open() {
    if (auto popup = create())
        popup->show();
}

ConfigPopup* ConfigPopup::create() {
    auto ret = new ConfigPopup();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool ConfigPopup::init() {
    if (!Popup::init(290.f, 240.f, "GJ_square02.png"))
        return false;

    this->setKeyboardEnabled(true);
    state().configOpen = true;

    float const H = m_size.height;

    buildTitle();
    buildToggle();

    auto& level = state().current;
    buildRow(m_deafen, &level.deafenPercentage, "Deafen at",
             H - 102.f, H - 128.f, menu_selector(ConfigPopup::onDeafenSlider));
    buildRow(m_undeafen, &level.undeafenPercentage, "Undeafen at",
             H - 162.f, H - 188.f, menu_selector(ConfigPopup::onUndeafenSlider));

    buildFooter();
    return true;
}

void ConfigPopup::buildTitle() {
    auto title = CCLabelBMFont::create("AutoDeafen", "goldFont.fnt");
    title->setAnchorPoint({0.5f, 0.5f});
    title->setScale(0.9f);
    title->setPosition(ccp(m_size.width / 2.f, m_size.height - 16.f));
    m_mainLayer->addChild(title);
}

void ConfigPopup::buildToggle() {
    auto offSpr = ButtonSprite::create("AutoDeafen: OFF", 180, 0, 0.55f, false,
                                       "bigFont.fnt", "GJ_button_04.png", 28.f);
    auto onSpr = ButtonSprite::create("AutoDeafen: ON", 180, 0, 0.55f, false,
                                      "bigFont.fnt", "GJ_button_01.png", 28.f);

    m_enabledToggle = CCMenuItemToggler::create(
        offSpr, onSpr, this, menu_selector(ConfigPopup::onToggleEnabled));
    m_enabledToggle->setPosition(ccp(m_size.width / 2.f, m_size.height - 55.f));
    m_enabledToggle->toggle(state().current.enabled);

    auto menu = CCMenu::create();
    menu->setPosition({0, 0});
    menu->addChild(m_enabledToggle);
    m_mainLayer->addChild(menu);
}

void ConfigPopup::buildRow(ThresholdRow& row, float* value, char const* title,
                           float rowY, float sliderY, SEL_MenuHandler onSlider) {
    float const W = m_size.width;
    row.value = value;

    auto label = CCLabelBMFont::create(title, "bigFont.fnt");
    label->setAnchorPoint({0.f, 0.5f});
    label->setScale(0.48f);
    label->setPosition(ccp(30.f, rowY));
    m_mainLayer->addChild(label);

    row.input = TextInput::create(50.f, "0-100");
    row.input->setCommonFilter(CommonFilter::Float);
    row.input->setNumericMode(true); // numeric keyboard on mobile
    row.input->setMaxCharCount(6);
    row.input->setString(formatPercent(*value));
    row.input->setScale(0.72f);
    row.input->setPosition(ccp(W - 88.f, rowY));
    row.input->setCallback([&row](std::string const& text) {
        auto parsed = geode::utils::numFromString<float>(text);
        if (parsed.isErr()) return; // empty or not a number yet
        float val = std::clamp(parsed.unwrap(), 0.f, 100.f);
        *row.value = val;
        if (row.slider)
            row.slider->setValue(val / 100.f);
    });
    m_mainLayer->addChild(row.input);

    auto percent = CCLabelBMFont::create("%", "bigFont.fnt");
    percent->setAnchorPoint({0.f, 0.5f});
    percent->setScale(0.38f);
    percent->setPosition(ccp(W - 60.f, rowY));
    m_mainLayer->addChild(percent);

    row.slider = Slider::create(this, onSlider, 0.8f);
    row.slider->setPosition(ccp(W / 2.f, sliderY));
    row.slider->setValue(*value / 100.f);
    m_mainLayer->addChild(row.slider);
}

void ConfigPopup::buildFooter() {
    float const W = m_size.width;

    bool connected = vencord::isReachable();
    auto status = CCLabelBMFont::create(
        connected ? "Discord: Connected" : "Discord: Disconnected", "chatFont.fnt");
    status->setAnchorPoint({0.5f, 0.5f});
    status->setScale(0.52f);
    status->setPosition(ccp(W / 2.f, 22.f));
    status->setColor(connected ? ccc3(0, 210, 80) : ccc3(210, 60, 60));
    m_mainLayer->addChild(status);

    auto version = CCLabelBMFont::create(
        Mod::get()->getVersion().toVString().c_str(), "chatFont.fnt");
    version->setAnchorPoint({1.f, 0.f});
    version->setScale(0.38f);
    version->setPosition(ccp(W - 8.f, 8.f));
    version->setColor(ccc3(120, 120, 120));
    m_mainLayer->addChild(version);
}

void ConfigPopup::onToggleEnabled(CCObject*) {
    auto& level = state().current;
    level.enabled = !level.enabled;

    if (auto playLayer = PlayLayer::get())
        controller::onEnabledToggled(playLayer->getCurrentPercent());
}

void ConfigPopup::onDeafenSlider(CCObject* sender) {
    applySlider(m_deafen, sender);
}

void ConfigPopup::onUndeafenSlider(CCObject* sender) {
    applySlider(m_undeafen, sender);
}

void ConfigPopup::applySlider(ThresholdRow& row, CCObject* sender) {
    auto thumb = static_cast<SliderThumb*>(sender);
    float val = std::clamp(std::round(thumb->getValue() * 100.f), 0.f, 100.f);
    *row.value = val;
    if (row.input)
        row.input->setString(formatPercent(val));
}

void ConfigPopup::onClose(CCObject* sender) {
    store::saveLevel(state().current);
    store::save();
    state().configOpen = false;
    Popup::onClose(sender);
}

} // namespace autodeafen::ui
