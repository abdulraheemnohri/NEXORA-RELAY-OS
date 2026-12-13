#pragma once

#include "nexora/core.hpp"

#include <cstddef>
#include <deque>
#include <mutex>
#include <vector>

namespace nexora {

enum class TransportState { closed, open };

struct ReceiveResult {
    Status status{};
    Frame frame{};
    bool has_frame{false};
};

class ITransport {
public:
    virtual ~ITransport() = default;
    [[nodiscard]] virtual Status open() = 0;
    [[nodiscard]] virtual Status close() = 0;
    [[nodiscard]] virtual Status send(const Frame& frame) = 0;
    [[nodiscard]] virtual ReceiveResult receive() = 0;
    [[nodiscard]] virtual TransportState state() const noexcept = 0;
};

// Deterministic in-process transport for tests and development.
// It does not create sockets or communicate with another device.
class LoopbackTransport final : public ITransport {
public:
    explicit LoopbackTransport(std::size_t queue_limit = 128);

    [[nodiscard]] Status open() override;
    [[nodiscard]] Status close() override;
    [[nodiscard]] Status send(const Frame& frame) override;
    [[nodiscard]] ReceiveResult receive() override;
    [[nodiscard]] TransportState state() const noexcept override;
    [[nodiscard]] std::size_t queued_frames() const noexcept;

private:
    const std::size_t queue_limit_;
    mutable std::mutex mutex_;
    TransportState state_{TransportState::closed};
    std::deque<std::vector<std::byte>> inbound_{};
};

} // namespace nexora
