#pragma once

#include <Geode/Geode.hpp>
#include <string>

namespace autodeafen::ui {
    using namespace geode::prelude;

    class UpdatePopup : public geode::Popup {
    public:
        static UpdatePopup* create(std::string current, std::string latest);
        void                onDownload(CCObject*);

    protected:
        bool init() override;

        std::string m_current;
        std::string m_latest;
    };

} // namespace autodeafen::ui
