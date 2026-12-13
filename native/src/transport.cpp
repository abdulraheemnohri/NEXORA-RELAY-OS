#include "nexora/transport.hpp"

namespace nexora {

LoopbackTransport::LoopbackTransport(std::size_t queue_limit)
    : queue_limit_(queue_limit == 0 ? 1 : queue_limit) {}

Status LoopbackTransport::open() {
    std::lock_guard lock(mutex_);
    if (state_ == TransportState::open) {
        return Status::success();
    }
    state_ = TransportState::open;
    return Status::success();
}

Status LoopbackTransport::close() {
    std::lock_guard lock(mutex_);
    state_ = TransportState::closed;
    inbound_.clear();
    return Status::success();
}

Status LoopbackTransport::send(const Frame& frame) {
    std::vector<std::byte> wire;
    const auto encoded = encode_frame(frame, wire);
    if (!encoded.ok()) {
        return encoded;
    }

    std::lock_guard lock(mutex_);
    if (state_ != TransportState::open) {
        return Status::failure(ErrorCode::transport_unavailable, "Transport is closed");
    }
    if (inbound_.size() >= queue_limit_) {
        return Status::failure(ErrorCode::transport_unavailable, "Transport queue is full");
    }
    inbound_.push_back(std::move(wire));
    return Status::success();
}

ReceiveResult LoopbackTransport::receive() {
    std::lock_guard lock(mutex_);
    if (state_ != TransportState::open) {
        return {Status::failure(ErrorCode::transport_unavailable, "Transport is closed"), {}, false};
    }
    if (inbound_.empty()) {
        return {Status::success(), {}, false};
    }

    auto wire = std::move(inbound_.front());
    inbound_.pop_front();
    auto decoded = decode_frame(wire);
    if (!decoded.status.ok()) {
        return {decoded.status, {}, false};
    }
    return {Status::success(), std::move(decoded.frame), true};
}

TransportState LoopbackTransport::state() const noexcept {
    std::lock_guard lock(mutex_);
    return state_;
}

std::size_t LoopbackTransport::queued_frames() const noexcept {
    std::lock_guard lock(mutex_);
    return inbound_.size();
}

} // namespace nexora
