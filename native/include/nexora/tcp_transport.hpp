#pragma once

#include "nexora/transport.hpp"

#include <cstdint>
#include <string>

namespace nexora {

// Cross-platform TCP stream adapter. One instance owns at most one listener
// and one accepted/connected peer. Call methods from one I/O thread.
class TcpTransport final {
public:
    TcpTransport() = default;
    ~TcpTransport();
    TcpTransport(const TcpTransport&) = delete;
    TcpTransport& operator=(const TcpTransport&) = delete;

    [[nodiscard]] Status listen(std::uint16_t port, const std::string& bind_address = "0.0.0.0");
    [[nodiscard]] Status accept(std::uint32_t timeout_ms);
    [[nodiscard]] Status connect(const std::string& host, std::uint16_t port,
                                 std::uint32_t timeout_ms);
    [[nodiscard]] Status send(const Frame& frame, std::uint32_t timeout_ms);
    [[nodiscard]] ReceiveResult receive(std::uint32_t timeout_ms);
    [[nodiscard]] Status close() noexcept;
    [[nodiscard]] bool connected() const noexcept;
    [[nodiscard]] std::uint16_t local_port() const noexcept;

private:
    std::intptr_t listener_{-1};
    std::intptr_t peer_{-1};
};

} // namespace nexora
