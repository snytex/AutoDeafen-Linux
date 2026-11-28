#pragma once

#include <Geode/Geode.hpp>

namespace autodeafen::ui {
    using namespace geode::prelude;

    // The settings popup that opens from the pause menu.
    class ConfigPopup : public geode::Popup {
    public:
        static void open();

        void onClose(CCObject*) override;

    protected:
        struct ThresholdRow {
            TextInput* input  = nullptr;
            Slider*    slider = nullptr;
            short*     value  = nullptr;
        };

        static ConfigPopup* create();
        bool                init() override;

        void buildTitle();
        void buildToggle();
        void buildRow(
            ThresholdRow&   row,
            short*          value,
            char const*     title,
            float           rowY,
            float           sliderY,
            SEL_MenuHandler onSlider
        );
        void buildFooter();

        void onToggleEnabled(CCObject*);
        void onDeafenSlider(CCObject* sender);
        void onUndeafenSlider(CCObject* sender);
        void applySlider(ThresholdRow& row, CCObject* sender);

        CCMenuItemToggler* m_enabledToggle = nullptr;
        ThresholdRow       m_deafen;
        ThresholdRow       m_undeafen;
    };

} // namespace autodeafen::ui
