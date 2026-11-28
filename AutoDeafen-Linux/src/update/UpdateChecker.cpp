#include "UpdateChecker.hpp"

#include "../ui/UpdatePopup.hpp"

#include <Geode/Geode.hpp>
#include <Geode/utils/VersionInfo.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/web.hpp>
#include <algorithm>
#include <cctype>

using namespace geode::prelude;

namespace autodeafen::update {
    namespace {

        constexpr auto VersionUrl =
            "https://raw.githubusercontent.com/snytex/AutoDeafen-Linux/refs/heads/master/version.txt";

        async::TaskHolder<web::WebResponse> g_updateTask;

        std::string normalizeVersion(std::string text) {
            text.erase(
                std::remove_if(text.begin(), text.end(), [](unsigned char c) { return std::isspace(c); }),
                text.end()
            );
            if (!text.empty() && text[0] == 'v')
                text.erase(0, 1);
            return text;
        }

        void onVersionFetched(web::WebResponse res) {
            if (!res.ok()) {
                log::error("[AUTODEAFEN UPDATE] Request failed. Status code: {}", res.code());
                return;
            }

            auto latest = normalizeVersion(res.string().unwrapOr(""));
            if (latest.empty()) {
                log::error("[AUTODEAFEN UPDATE] Remote version is empty, aborting.");
                return;
            }

            auto latestVer  = VersionInfo::parse(latest);
            auto currentVer = Mod::get()->getVersion();
            if (latestVer.isErr() || !(latestVer.unwrap() > currentVer)) {
                log::info("[AUTODEAFEN UPDATE] Up to date (remote '{}').", latest);
                return;
            }

            auto current = currentVer.toNonVString();
            log::info("[AUTODEAFEN UPDATE] Update available: {} -> {}", current, latest);

            // The popup has to be created on the main thread.
            Loader::get()->queueInMainThread([latest, current]() {
                if (auto popup = ui::UpdatePopup::create(current, latest))
                    popup->show();
            });
        }

    } // namespace

    void checkForUpdates() {
        auto req = web::WebRequest();
        g_updateTask.spawn(req.get(std::string(VersionUrl)), onVersionFetched);
    }

} // namespace autodeafen::update
