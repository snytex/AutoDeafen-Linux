#pragma once

#include "Level.hpp"

namespace autodeafen {

// Flags that only live for one attempt at a level.
struct AttemptState {
    bool deafened = false;              // we deafened during this attempt
    bool undeafenedByThreshold = false; // the undeafen % was reached
    bool died = false;

    void reset() { *this = AttemptState{}; }
};

// All runtime state of the mod in one place instead of loose globals.
struct State {
    AutoDeafenLevel current; // settings of the level being played / configured
    AttemptState attempt;
    bool isDeafened = false; // are we currently deafened on Discord
    bool configOpen = false; // is the config popup open
};

inline State& state() {
    static State s;
    return s;
}

} // namespace autodeafen
