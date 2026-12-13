#include "nexora/tcp_transport.hpp"

#include <array>
#include <chrono>
#include <cstring>
#include <limits>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace nexora {
namespace {
#ifdef _WIN32
using NativeSocket = SOCKET;
constexpr NativeSocket kInvalidSocket = INVALID_SOCKET;
bool initialize_sockets() {
    static const bool initialized = [] {
        WSADATA data{};
        return WSAStartup(MAKEWORD(2, 2), &data) == 0;
    }();
    return initialized;
}
void close_socket(NativeSocket socket) { if (socket != kInvalidSocket) closesocket(socket); }
int last_socket_error() { return WSAGetLastError(); }
bool would_block(int error) { return error == WSAEWOULDBLOCK || error == WSAEINPROGRESS; }
#else
using NativeSocket = int;
constexpr NativeSocket kInvalidSocket = -1;
bool initialize_sockets() { return true; }
void close_socket(NativeSocket socket) { if (socket != kInvalidSocket) ::close(socket); }
int last_socket_error() { return errno; }
bool would_block(int error) { return error == EINPROGRESS || error == EWOULDBLOCK; }
#endif

NativeSocket native(std::intptr_t value) { return static_cast<NativeSocket>(value); }
std::intptr_t stored(NativeSocket value) { return static_cast<std::intptr_t>(value); }

bool set_nonblocking(NativeSocket socket, bool enabled) {
#ifdef _WIN32
    u_long mode = enabled ? 1UL : 0UL;
    return ioctlsocket(socket, FIONBIO, &mode) == 0;
#else
    const int flags = fcntl(socket, F_GETFL, 0);
    if (flags < 0) return false;
    const int updated = enabled ? (flags | O_NONBLOCK) : (flags & ~O_NONBLOCK);
    return fcntl(socket, F_SETFL, updated) == 0;
#endif
}

bool wait_socket(NativeSocket socket, bool writing, std::uint32_t timeout_ms) {
    fd_set read_set;
    fd_set write_set;
    FD_ZERO(&read_set);
    FD_ZERO(&write_set);
    if (writing) FD_SET(socket, &write_set); else FD_SET(socket, &read_set);
    timeval timeout{};
    timeout.tv_sec = static_cast<long>(timeout_ms / 1000U);
    timeout.tv_usec = static_cast<long>((timeout_ms % 1000U) * 1000U);
#ifdef _WIN32
    const int ready = select(0, writing ? nullptr : &read_set,
                             writing ? &write_set : nullptr, nullptr, &timeout);
#else
    const int ready = select(socket + 1, writing ? nullptr : &read_set,
                             writing ? &write_set : nullptr, nullptr, &timeout);
#endif
    return ready > 0;
}

Status send_all(NativeSocket socket, const std::byte* data, std::size_t size,
                std::uint32_t timeout_ms) {
    std::size_t sent = 0;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeout_ms);
    while (sent < size) {
        const auto now = std::chrono::steady_clock::now();
        if (now >= deadline) return Status::failure(ErrorCode::timeout, "TCP send timed out");
        const auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - now);
        const auto wait_ms = static_cast<std::uint32_t>(remaining.count() > 0 ? remaining.count() : 1);
        if (!wait_socket(socket, true, wait_ms))
            return Status::failure(ErrorCode::timeout, "TCP send timed out");
#ifdef _WIN32
        const int chunk = static_cast<int>((size - sent) > static_cast<std::size_t>(INT_MAX)
                                               ? INT_MAX : (size - sent));
        const int count = ::send(socket, reinterpret_cast<const char*>(data + sent), chunk, 0);
#else
        const auto count = ::send(socket, data + sent, size - sent, MSG_NOSIGNAL);
#endif
        if (count <= 0) return Status::failure(ErrorCode::transport_unavailable, "TCP send failed");
        sent += static_cast<std::size_t>(count);
    }
    return Status::success();
}

Status receive_exact(NativeSocket socket, std::byte* data, std::size_t size,
                     std::uint32_t timeout_ms) {
    std::size_t received = 0;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeout_ms);
    while (received < size) {
        const auto now = std::chrono::steady_clock::now();
        if (now >= deadline) return Status::failure(ErrorCode::timeout, "TCP receive timed out");
        const auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - now);
        const auto wait_ms = static_cast<std::uint32_t>(remaining.count() > 0 ? remaining.count() : 1);
        if (!wait_socket(socket, false, wait_ms))
            return Status::failure(ErrorCode::timeout, "TCP receive timed out");
#ifdef _WIN32
        const int chunk = static_cast<int>((size - received) > static_cast<std::size_t>(INT_MAX)
                                               ? INT_MAX : (size - received));
        const int count = ::recv(socket, reinterpret_cast<char*>(data + received), chunk, 0);
#else
        const auto count = ::recv(socket, data + received, size - received, 0);
#endif
        if (count == 0) return Status::failure(ErrorCode::transport_unavailable, "Peer closed TCP connection");
        if (count < 0) return Status::failure(ErrorCode::transport_unavailable, "TCP receive failed");
        received += static_cast<std::size_t>(count);
    }
    return Status::success();
}

std::uint32_t read_payload_size(const std::array<std::byte, kFrameHeaderSize>& header) {
    std::uint32_t value = 0;
    for (std::size_t i = 14; i < 18; ++i)
        value = (value << 8U) | std::to_integer<std::uint8_t>(header[i]);
    return value;
}
} // namespace

TcpTransport::~TcpTransport() { (void)close(); }

Status TcpTransport::listen(std::uint16_t port, const std::string& bind_address) {
    if (listener_ != -1 || peer_ != -1)
        return Status::failure(ErrorCode::invalid_argument, "Close existing TCP sockets first");
    if (!initialize_sockets())
        return Status::failure(ErrorCode::internal_error, "Socket subsystem initialization failed");

    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;
    const auto service = std::to_string(port);
    addrinfo* addresses = nullptr;
    const char* host = bind_address.empty() || bind_address == "0.0.0.0" ? nullptr : bind_address.c_str();
    if (getaddrinfo(host, service.c_str(), &hints, &addresses) != 0)
        return Status::failure(ErrorCode::invalid_argument, "Invalid TCP bind address");

    NativeSocket selected = kInvalidSocket;
    for (auto* item = addresses; item != nullptr; item = item->ai_next) {
        auto candidate = ::socket(item->ai_family, item->ai_socktype, item->ai_protocol);
        if (candidate == kInvalidSocket) continue;
        int reuse = 1;
#ifdef _WIN32
        (void)setsockopt(candidate, SOL_SOCKET, SO_REUSEADDR,
                         reinterpret_cast<const char*>(&reuse), sizeof(reuse));
#else
        (void)setsockopt(candidate, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
#endif
        if (::bind(candidate, item->ai_addr, static_cast<int>(item->ai_addrlen)) == 0 &&
            ::listen(candidate, SOMAXCONN) == 0) {
            selected = candidate;
            break;
        }
        close_socket(candidate);
    }
    freeaddrinfo(addresses);
    if (selected == kInvalidSocket)
        return Status::failure(ErrorCode::transport_unavailable, "Unable to bind TCP listener");
    listener_ = stored(selected);
    return Status::success();
}

Status TcpTransport::accept(std::uint32_t timeout_ms) {
    if (listener_ == -1 || peer_ != -1)
        return Status::failure(ErrorCode::invalid_argument, "Listener unavailable or peer already connected");
    const auto server = native(listener_);
    if (!wait_socket(server, false, timeout_ms))
        return Status::failure(ErrorCode::timeout, "TCP accept timed out");
    sockaddr_storage address{};
#ifdef _WIN32
    int length = sizeof(address);
#else
    socklen_t length = sizeof(address);
#endif
    const auto accepted = ::accept(server, reinterpret_cast<sockaddr*>(&address), &length);
    if (accepted == kInvalidSocket)
        return Status::failure(ErrorCode::transport_unavailable, "TCP accept failed");
    peer_ = stored(accepted);
    return Status::success();
}

Status TcpTransport::connect(const std::string& host, std::uint16_t port,
                             std::uint32_t timeout_ms) {
    if (listener_ != -1 || peer_ != -1 || host.empty())
        return Status::failure(ErrorCode::invalid_argument, "Invalid TCP connect state or host");
    if (!initialize_sockets())
        return Status::failure(ErrorCode::internal_error, "Socket subsystem initialization failed");

    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    addrinfo* addresses = nullptr;
    const auto service = std::to_string(port);
    if (getaddrinfo(host.c_str(), service.c_str(), &hints, &addresses) != 0)
        return Status::failure(ErrorCode::invalid_argument, "Unable to resolve TCP host");

    NativeSocket selected = kInvalidSocket;
    for (auto* item = addresses; item != nullptr; item = item->ai_next) {
        auto candidate = ::socket(item->ai_family, item->ai_socktype, item->ai_protocol);
        if (candidate == kInvalidSocket) continue;
        if (!set_nonblocking(candidate, true)) { close_socket(candidate); continue; }
        const int result = ::connect(candidate, item->ai_addr, static_cast<int>(item->ai_addrlen));
        if (result != 0) {
            const int error = last_socket_error();
            if (!would_block(error) || !wait_socket(candidate, true, timeout_ms)) {
                close_socket(candidate);
                continue;
            }
            int socket_error = 0;
#ifdef _WIN32
            int error_length = sizeof(socket_error);
            (void)getsockopt(candidate, SOL_SOCKET, SO_ERROR,
                             reinterpret_cast<char*>(&socket_error), &error_length);
#else
            socklen_t error_length = sizeof(socket_error);
            (void)getsockopt(candidate, SOL_SOCKET, SO_ERROR, &socket_error, &error_length);
#endif
            if (socket_error != 0) { close_socket(candidate); continue; }
        }
        if (!set_nonblocking(candidate, false)) { close_socket(candidate); continue; }
        selected = candidate;
        break;
    }
    freeaddrinfo(addresses);
    if (selected == kInvalidSocket)
        return Status::failure(ErrorCode::transport_unavailable, "TCP connection failed or timed out");
    peer_ = stored(selected);
    return Status::success();
}

Status TcpTransport::send(const Frame& frame, std::uint32_t timeout_ms) {
    if (peer_ == -1) return Status::failure(ErrorCode::transport_unavailable, "No connected TCP peer");
    std::vector<std::byte> wire;
    const auto encoded = encode_frame(frame, wire);
    if (!encoded.ok()) return encoded;
    const auto status = send_all(native(peer_), wire.data(), wire.size(), timeout_ms);
    if (!status.ok()) (void)close();
    return status;
}

ReceiveResult TcpTransport::receive(std::uint32_t timeout_ms) {
    if (peer_ == -1)
        return {Status::failure(ErrorCode::transport_unavailable, "No connected TCP peer"), {}, false};
    std::array<std::byte, kFrameHeaderSize> header{};
    auto status = receive_exact(native(peer_), header.data(), header.size(), timeout_ms);
    if (!status.ok()) { if (status.code != ErrorCode::timeout) (void)close(); return {status, {}, false}; }
    const auto payload_size = read_payload_size(header);
    if (payload_size > kMaxPayloadSize) {
        (void)close();
        return {Status::failure(ErrorCode::malformed_frame, "TCP frame exceeds maximum payload"), {}, false};
    }
    std::vector<std::byte> wire(header.begin(), header.end());
    wire.resize(kFrameHeaderSize + payload_size);
    if (payload_size > 0) {
        status = receive_exact(native(peer_), wire.data() + kFrameHeaderSize, payload_size, timeout_ms);
        if (!status.ok()) { (void)close(); return {status, {}, false}; }
    }
    auto decoded = decode_frame(wire);
    if (!decoded.status.ok()) { (void)close(); return {decoded.status, {}, false}; }
    return {Status::success(), std::move(decoded.frame), true};
}

Status TcpTransport::close() noexcept {
    if (peer_ != -1) { close_socket(native(peer_)); peer_ = -1; }
    if (listener_ != -1) { close_socket(native(listener_)); listener_ = -1; }
    return Status::success();
}

bool TcpTransport::connected() const noexcept { return peer_ != -1; }

std::uint16_t TcpTransport::local_port() const noexcept {
    if (listener_ == -1) return 0;
    sockaddr_storage address{};
#ifdef _WIN32
    int length = sizeof(address);
#else
    socklen_t length = sizeof(address);
#endif
    if (getsockname(native(listener_), reinterpret_cast<sockaddr*>(&address), &length) != 0) return 0;
    if (address.ss_family == AF_INET)
        return ntohs(reinterpret_cast<const sockaddr_in*>(&address)->sin_port);
    if (address.ss_family == AF_INET6)
        return ntohs(reinterpret_cast<const sockaddr_in6*>(&address)->sin6_port);
    return 0;
}

} // namespace nexora
