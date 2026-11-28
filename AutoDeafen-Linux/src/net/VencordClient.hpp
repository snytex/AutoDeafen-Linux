#pragma once

#include <string_view>

// Talks to the Vencord plugin over a local TCP socket (127.0.0.1:8787).
namespace autodeafen::vencord {

    constexpr unsigned short Port = 8787;

    bool sendMessage(std::string_view message);
    bool isReachable();

} // namespace autodeafen::vencord
