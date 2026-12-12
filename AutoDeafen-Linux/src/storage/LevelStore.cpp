#include "LevelStore.hpp"

#include "../core/Config.hpp"
#include "../core/State.hpp"

#include <asp/fs/std.hpp>
#include <cstring>
#include <fstream>
#include <vector>
#include <optional>
#include <filesystem>

using namespace geode::prelude;

namespace autodeafen::store {
    namespace {

        constexpr char        HeaderV1[] = "ad1";
        constexpr char        HeaderV2[] = "ad2";
        constexpr char        HeaderV3[] = "ad3";
        constexpr std::size_t HeaderSize = 4; // 3 characters + '\0'

        std::vector<AutoDeafenLevel>& levels() {
            static std::vector<AutoDeafenLevel> s_levels;
            return s_levels;
        }

        asp::fs::Path savePath() {
            return Mod::get()->getSaveDir() / ".autodeafen";
        }

        std::optional<std::filesystem::path> stdSavePath() {
            auto result = savePath().toStdPath();
            if (result.isErr()) {
                log::error("AutoDeafen: invalid save path: {}", result.unwrapErr());
                return std::nullopt;
            }
            return result.unwrap();
        }

        template <typename T> void writeValue(std::ostream& out, T const& value) {
            out.write(reinterpret_cast<char const*>(&value), sizeof(T));
        }

        template <typename T> bool readValue(std::istream& in, T& value) {
            return static_cast<bool>(in.read(reinterpret_cast<char*>(&value), sizeof(T)));
        }

        void readLegacyEntries(std::istream& in, bool hasUndeafenPercentage) {
            while (true) {
                AutoDeafenLevel level;
                short           deafen   = 0;
                short           undeafen = static_cast<short>(DefaultUndeafenPercentage);
                if (!readValue(in, level.enabled) || !readValue(in, level.levelType) || !readValue(in, level.id)
                    || !readValue(in, deafen))
                    break;
                if (hasUndeafenPercentage && !readValue(in, undeafen))
                    break;
                level.deafenPercentage   = deafen;
                level.undeafenPercentage = undeafen;
                levels().push_back(level);
            }
        }

        void readEntries(std::istream& in) {
            while (true) {
                AutoDeafenLevel level;
                if (!readValue(in, level.enabled) || !readValue(in, level.levelType) || !readValue(in, level.id)
                    || !readValue(in, level.deafenPercentage) || !readValue(in, level.undeafenPercentage))
                    break;
                levels().push_back(level);
            }
        }

        AutoDeafenLevel* findMutable(int id, short levelType) {
            for (auto& level : levels()) {
                if (level.isSameLevel(id, levelType))
                    return &level;
            }
            return nullptr;
        }

        bool matchesDefaults(AutoDeafenLevel const& level) {
            return level.enabled == config::enabledByDefault() && level.deafenPercentage == config::defaultPercentage()
                && level.undeafenPercentage == DefaultUndeafenPercentage;
        }

    } // namespace

    void load() {
        auto path = stdSavePath();
        if (!path)
            return;
        log::info("Loading .autodeafen file from {}", savePath().string());

        std::ifstream file(*path, std::ios::binary);

        if (!file.is_open()) {
            log::warn(
                "AutoDeafen file failed when trying to open and load (probably "
                "just doesn't exist). Will create a new one on exit."
            );
            return;
        }

        levels().clear();

        char header[HeaderSize]{};
        file.read(header, HeaderSize);

        if (std::strncmp(header, HeaderV3, HeaderSize) == 0) {
            log::info("Loading autodeafen file version 3.");
            readEntries(file);
        } else if (std::strncmp(header, HeaderV2, HeaderSize) == 0) {
            log::info("Loading autodeafen file version 2 (will upgrade on next save).");
            readLegacyEntries(file, true);
        } else if (std::strncmp(header, HeaderV1, HeaderSize) == 0) {
            log::info("Loading autodeafen file version 1 (will upgrade on next save).");
            readLegacyEntries(file, false);
        } else {
            log::warn("Unknown .autodeafen header, ignoring file.");
        }

        log::info("Loaded {} level entries from .autodeafen file.", levels().size());
    }

    void save() {
        auto path = stdSavePath();
        if (!path)
            return;
        log::info("Saving .autodeafen file to {}", savePath().string());

        std::ofstream file(*path, std::ios::binary);

        if (!file.is_open()) {
            log::error("AutoDeafen file failed when trying to open and save.");
            return;
        }

        file.write(HeaderV3, HeaderSize);

        for (auto const& entry : levels()) {
            if (!entry.isValid()) {
                log::warn(
                    "Deleted corrupted autodeafen save entry {} percentage {} levelType {}",
                    entry.id,
                    entry.deafenPercentage,
                    entry.levelType
                );
                continue;
            }

            writeValue(file, entry.enabled);
            writeValue(file, entry.levelType);
            writeValue(file, entry.id);
            writeValue(file, entry.deafenPercentage);
            writeValue(file, entry.undeafenPercentage);

            if (!file) {
                log::error("An error occurred when writing .autodeafen file.");
                break;
            }
        }

        log::debug("Finished saving .autodeafen file.");
    }

    void saveLevel(AutoDeafenLevel const& level) {
        log::info("Saving level {}", level.id);

        if (auto* existing = findMutable(level.id, level.levelType)) {
            *existing = level;
            return;
        }

        if (!matchesDefaults(level) && level.isValid())
            levels().push_back(level);

        if (config::additionalDebugging())
            debugDump();
    }

    std::optional<AutoDeafenLevel> find(int id, short levelType) {
        if (auto* level = findMutable(id, levelType))
            return *level;
        return std::nullopt;
    }

    void debugDump() {
        log::info("Running debugs");
        log::info("Loaded levels are:");
        for (auto const& level : levels()) {
            log::info(
                "Id {} of type {} with enabled {} and percentage {}",
                level.id,
                level.levelType,
                level.enabled,
                level.deafenPercentage
            );
        }
        auto const& current = state().current;
        log::info("Currently loaded level is:");
        log::info(
            "Id {} of type {} with enabled {} and percentage {}",
            current.id,
            current.levelType,
            current.enabled,
            current.deafenPercentage
        );
    }

} // namespace autodeafen::store
