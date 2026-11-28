#include <Geode/Geode.hpp>
#include <Geode/modify/GManager.hpp>
#include <Geode/modify/LoadingLayer.hpp>

#include "../core/State.hpp"
#include "../storage/LevelStore.hpp"

using namespace geode::prelude;
using namespace autodeafen;

class $modify(AutoDeafenGManager, GManager) {
    bool save(bool async) {
        bool result = GManager::save(async);

        auto const& current = state().current;
        if (current.id != 0 || current.levelType != 0)
            store::saveLevel(current);
        store::save();

        return result;
    }
};

class $modify(AutoDeafenLoadingLayer, LoadingLayer) {
    bool init(bool p0) {
        if (!LoadingLayer::init(p0))
            return false;

        static bool s_loaded = false;
        if (!s_loaded) {
            store::load();
            s_loaded = true;
        }
        return true;
    }
};
