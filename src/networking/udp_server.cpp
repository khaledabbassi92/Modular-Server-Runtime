#include "ssa/udp_server.hpp"
#include <cstring>
#include <cerrno>
#include <iostream>
#include <sstream>
#include <vector>
#ifdef _WIN32
  #define NOMINMAX
  #include <winsock2.h>
  #include <ws2tcpip.h>
  using socket_length = int;
  using native_socket = SOCKET;
  constexpr native_socket invalid_socket = INVALID_SOCKET;
  #define close_socket closesocket
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>
  using socket_length = socklen_t;
  using native_socket = int;
  constexpr native_socket invalid_socket = -1;
  #define close_socket close
#endif

namespace ssa {
struct UdpServer::Impl {
    ServerRuntime& runtime;
    std::string address;
    std::uint16_t requested_port;
    std::uint16_t actual_port{};
    native_socket socket{invalid_socket};
    Impl(ServerRuntime& r, std::string a, std::uint16_t p) : runtime(r), address(std::move(a)), requested_port(p) {}
};
UdpServer::UdpServer(ServerRuntime& runtime, std::string bind_address, std::uint16_t port)
    : impl_(new Impl(runtime, std::move(bind_address), port)) {}
UdpServer::~UdpServer() {
    if (impl_->socket != invalid_socket) close_socket(impl_->socket);
#ifdef _WIN32
    WSACleanup();
#endif
    delete impl_;
}
std::uint16_t UdpServer::port() const noexcept { return impl_->actual_port; }
bool UdpServer::run() {
#ifdef _WIN32
    WSADATA data{};
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return false;
#endif
    impl_->socket = ::socket(AF_INET, SOCK_DGRAM, 0);
    if (impl_->socket == invalid_socket) return false;
    sockaddr_in endpoint{};
    endpoint.sin_family = AF_INET;
    endpoint.sin_port = htons(impl_->requested_port);
    if (inet_pton(AF_INET, impl_->address.c_str(), &endpoint.sin_addr) != 1) return false;
    if (::bind(impl_->socket, reinterpret_cast<sockaddr*>(&endpoint), sizeof(endpoint)) != 0) return false;
    socket_length length = sizeof(endpoint);
    if (getsockname(impl_->socket, reinterpret_cast<sockaddr*>(&endpoint), &length) == 0)
        impl_->actual_port = ntohs(endpoint.sin_port);
    impl_->runtime.log("UDP server listening at " + impl_->address + ":" + std::to_string(impl_->actual_port));
    while (impl_->runtime.running()) {
        char buffer[4096]{};
        sockaddr_in peer{};
        socket_length peer_length = sizeof(peer);
#ifdef _WIN32
        int received = recvfrom(impl_->socket, buffer, static_cast<int>(sizeof(buffer)-1), 0,
                                reinterpret_cast<sockaddr*>(&peer), &peer_length);
#else
        auto received = recvfrom(impl_->socket, buffer, sizeof(buffer)-1, 0,
                                 reinterpret_cast<sockaddr*>(&peer), &peer_length);
#endif
        if (received < 0) {
#ifdef _WIN32
            if (WSAGetLastError() == WSAEINTR) continue;
#else
            if (errno == EINTR) continue;
#endif
            break;
        }
        std::string request(buffer, static_cast<std::size_t>(received));
        std::istringstream input(request);
        std::string command;
        input >> command;
        std::string arguments;
        std::getline(input, arguments);
        if (!arguments.empty() && arguments.front() == ' ') arguments.erase(0, 1);
        const auto result = impl_->runtime.commands().dispatch(command, arguments);
        const std::string response = (result.success ? "OK " : "ERR ") + result.message;
        sendto(impl_->socket, response.data(), static_cast<int>(response.size()), 0,
               reinterpret_cast<sockaddr*>(&peer), peer_length);
        impl_->runtime.log("request '" + command + "' processed");
    }
    return true;
}
}
