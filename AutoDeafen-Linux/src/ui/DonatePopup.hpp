#pragma once

#include <Geode/Geode.hpp>

namespace autodeafen::ui {
    using namespace geode::prelude;

    class DonatePopup : public geode::Popup {
    public:
        static void showIfNeeded();

    protected:
        static DonatePopup* create();
        bool                init() override;

        void onKofi(CCObject*);
        void onNeverAgain(CCObject*);
        void onCloseButton(CCObject*);
    };

} // namespace autodeafen::ui
