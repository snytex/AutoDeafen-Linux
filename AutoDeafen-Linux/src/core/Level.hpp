#pragma once

#include <Geode/Geode.hpp>

namespace autodeafen {

namespace LevelKind {
    constexpr short Normal = 0;
    constexpr short Local = 1; // local / editor levels
    constexpr short DailyWeekly = 2;
    constexpr short Gauntlet = 3;
}

constexpr float DefaultUndeafenPercentage = 100.f;

struct AutoDeafenLevel {
    bool enabled = false;
    short levelType = LevelKind::Normal;
    int id = 0;
    float deafenPercentage = 50.f;
    float undeafenPercentage = DefaultUndeafenPercentage;

    AutoDeafenLevel() = default;
    AutoDeafenLevel(bool enabled_, short levelType_, int id_, float deafen, float undeafen)
        : enabled(enabled_), levelType(levelType_), id(id_),
          deafenPercentage(deafen), undeafenPercentage(undeafen) {}

    bool isSameLevel(int otherId, short otherType) const {
        return id == otherId && levelType == otherType;
    }

    bool isValid() const {
        return deafenPercentage >= 0 && deafenPercentage <= 100 &&
               undeafenPercentage >= 0 && undeafenPercentage <= 100 &&
               levelType >= LevelKind::Normal && levelType <= LevelKind::Gauntlet &&
               id >= 0;
    }
};

// Maps a GJGameLevel to one of the LevelKind values.
short levelKindOf(GJGameLevel* level);

} // namespace autodeafen
