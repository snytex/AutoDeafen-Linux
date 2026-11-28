#pragma once

#include <Geode/Geode.hpp>
#include <algorithm>

namespace autodeafen::config {

    inline bool enabledByDefault() {
        return geode::Mod::get()->getSettingValue<bool>("Enabled by Default");
    }

    inline short defaultPercentage() {
        auto value = geode::Mod::get()->getSettingValue<int64_t>("Default Percentage");
        return static_cast<short>(std::clamp<int64_t>(value, 0, 100));
    }

    inline bool enabledInPractice() {
        return geode::Mod::get()->getSettingValue<bool>("Enabled in Practice Mode");
    }

    inline bool additionalDebugging() {
        return geode::Mod::get()->getSettingValue<bool>("Additional Debugging");
    }

} // namespace autodeafen::config
