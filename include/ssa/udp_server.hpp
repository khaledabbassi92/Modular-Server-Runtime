#pragma once
#include "ssa/server_runtime.hpp"
#include <cstdint>
#include <string>

namespace ssa {
class UdpServer {
public:
    UdpServer(ServerRuntime& runtime, std::string bind_address, std::uint16_t port);
    ~UdpServer();
    UdpServer(const UdpServer&) = delete;
    UdpServer& operator=(const UdpServer&) = delete;
    bool run();
    std::uint16_t port() const noexcept;
private:
    struct Impl;
    Impl* impl_;
};
}
