#include "Level.hpp"

namespace autodeafen {

short levelKindOf(GJGameLevel* level) {
    if (level->m_levelType != GJLevelType::Saved)
        return LevelKind::Local;
    if (level->m_dailyID > 0)
        return LevelKind::DailyWeekly;
    if (level->m_gauntletLevel)
        return LevelKind::Gauntlet;
    return LevelKind::Normal;
}

} // namespace autodeafen
