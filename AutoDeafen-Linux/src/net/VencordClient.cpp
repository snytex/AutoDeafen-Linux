// Winsock has to be included before anything that might pull in <windows.h>.
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

#include "VencordClient.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace autodeafen::vencord {
    namespace {

        // raii wrappers so every early return cleans up correctly
        class WinsockSession {
        public:
            WinsockSession() {
                WSADATA data;
                m_ok = WSAStartup(MAKEWORD(2, 2), &data) == 0;
            }
            ~WinsockSession() {
                if (m_ok)
                    WSACleanup();
            }
            WinsockSession(WinsockSession const&)            = delete;
            WinsockSession& operator=(WinsockSession const&) = delete;
            explicit        operator bool() const { return m_ok; }

        private:
            bool m_ok = false;
        };

        class Socket {
        public:
            Socket() : m_handle(::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)) {}
            ~Socket() {
                if (m_handle != INVALID_SOCKET)
                    ::closesocket(m_handle);
            }
            Socket(Socket const&)             = delete;
            Socket&  operator=(Socket const&) = delete;
            explicit operator bool() const { return m_handle != INVALID_SOCKET; }
            SOCKET   get() const { return m_handle; }

        private:
            SOCKET m_handle;
        };

        sockaddr_in loopbackAddress() {
            sockaddr_in addr{};
            addr.sin_family = AF_INET;
            addr.sin_port   = htons(Port);
            inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
            return addr;
        }

    } // namespace

    bool sendMessage(std::string_view message) {
        WinsockSession winsock;
        if (!winsock)
            return false;

        Socket sock;
        if (!sock)
            return false;

        auto addr = loopbackAddress();
        if (::connect(sock.get(), reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR) {
            log::warn("AutoDeafen: failed to connect to Vencord (port {}). Is the Vencord plugin running?", Port);
            return false;
        }

        ::send(sock.get(), message.data(), static_cast<int>(message.size()), 0);
        log::info("AutoDeafen: sent '{}' to Vencord.", message);
        return true;
    }

    bool isReachable() {
        WinsockSession winsock;
        if (!winsock)
            return false;

        Socket sock;
        if (!sock)
            return false;

        u_long nonblocking = 1;
        ::ioctlsocket(sock.get(), FIONBIO, &nonblocking);

        auto addr = loopbackAddress();
        ::connect(sock.get(), reinterpret_cast<sockaddr*>(&addr), sizeof(addr));

        fd_set writeSet, exceptSet;
        FD_ZERO(&writeSet);
        FD_ZERO(&exceptSet);
        FD_SET(sock.get(), &writeSet);
        FD_SET(sock.get(), &exceptSet);

        timeval timeout{0, 150000};
        int     result = ::select(0, nullptr, &writeSet, &exceptSet, &timeout);

        return result > 0 && FD_ISSET(sock.get(), &writeSet) && !FD_ISSET(sock.get(), &exceptSet);
    }

} // namespace autodeafen::vencord
