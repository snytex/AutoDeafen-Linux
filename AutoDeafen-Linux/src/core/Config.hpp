#pragma once

#include <Geode/Geode.hpp>
#include <algorithm>

namespace autodeafen::config {

    inline bool enabledByDefault() {
        return geode::Mod::get()->getSettingValue<bool>("Enabled by Default");
    }

    inline float defaultPercentage() {
        auto value = geode::Mod::get()->getSettingValue<double>("Default Percentage");
        return static_cast<float>(std::clamp(value, 0.0, 100.0));
    }

    inline bool enabledInPractice() {
        return geode::Mod::get()->getSettingValue<bool>("Enabled in Practice Mode");
    }

    inline bool additionalDebugging() {
        return geode::Mod::get()->getSettingValue<bool>("Additional Debugging");
    }

} // namespace autodeafen::config
