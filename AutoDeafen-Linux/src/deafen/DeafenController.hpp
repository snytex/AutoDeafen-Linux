#pragma once

namespace autodeafen::controller {

    bool isEnabledForMode(bool practiceMode);

    void deafen();
    void undeafen();

    void resetAttempt();

    // Called every frame while playing with the current level percentage.
    void onProgress(float percent);

    // P1  died in normal level.
    void onDeath();

    // Level completed / quit: release deafen if user caused it.
    void onAttemptEnded();

    // User flipped the enable toggle in the config popup while in a level.
    void onEnabledToggled(float currentPercent);

} // namespace autodeafen::controller
