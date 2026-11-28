#pragma once

#include "../core/Level.hpp"

#include <optional>

namespace autodeafen::store {

    void load();
    void save();
    void saveLevel(AutoDeafenLevel const& level);

    std::optional<AutoDeafenLevel> find(int id, short levelType);

    void debugDump();

} // namespace autodeafen::store
