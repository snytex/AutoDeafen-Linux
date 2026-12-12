#include "DeafenController.hpp"

#include "../core/Config.hpp"
#include "../core/State.hpp"
#include "../net/VencordClient.hpp"

namespace autodeafen::controller {

    bool isEnabledForMode(bool practiceMode) {
        return !practiceMode || config::enabledInPractice();
    }

    void deafen() {
        auto& s = state();
        if (!s.current.enabled || s.isDeafened)
            return;
        if (vencord::sendMessage("deafen\n"))
            s.isDeafened = true;
    }

    void undeafen() {
        auto& s = state();
        if (!s.isDeafened)
            return;
        vencord::sendMessage("undeafen\n");
        s.isDeafened = false;
    }

    void resetAttempt() {
        state().attempt.reset();
    }

    void onProgress(float percent) {
        auto&       s       = state();
        auto const& level   = s.current;
        auto&       attempt = s.attempt;

        if (!level.enabled)
            return;

        if (!attempt.deafened && !attempt.undeafenedByThreshold && percent >= level.deafenPercentage
            && percent < 100.f) {
            attempt.deafened = true;
            deafen();
        }

        if (attempt.deafened && !attempt.undeafenedByThreshold && s.isDeafened && level.undeafenPercentage < 100.f
            && percent >= level.undeafenPercentage) {
            attempt.undeafenedByThreshold = true;
            undeafen();
        }

        // Dropped below the deafen threshold (e.g. switched startpos)
        if (percent < level.deafenPercentage && s.isDeafened && !attempt.undeafenedByThreshold) {
            attempt.deafened = false;
            undeafen();
        }
    }

    void onDeath() {
        auto& attempt = state().attempt;
        if (attempt.deafened && !attempt.died) {
            attempt.died = true;
            undeafen();
        }
    }

    void onAttemptEnded() {
        auto& attempt = state().attempt;
        if (attempt.deafened) {
            attempt.deafened = false;
            undeafen();
        }
    }

    void onEnabledToggled(float currentPercent) {
        auto& s = state();
        if (!s.current.enabled && s.isDeafened) {
            undeafen();
        } else if (s.current.enabled && currentPercent >= s.current.deafenPercentage) {
            s.attempt.deafened = true;
            deafen();
        }
    }

} // namespace autodeafen::controller
