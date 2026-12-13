#include "nexora/core.hpp"

#include <array>
#include <limits>

namespace nexora {
namespace {
constexpr std::array<std::byte, 4> kMagic{
    std::byte{'N'}, std::byte{'X'}, std::byte{'R'}, std::byte{'L'}
};

std::uint8_t as_u8(std::byte value) {
    return std::to_integer<std::uint8_t>(value);
}

void append_u64(std::vector<std::byte>& out, std::uint64_t value) {
    for (int shift = 56; shift >= 0; shift -= 8) {
        out.push_back(static_cast<std::byte>((value >> shift) & 0xffU));
    }
}

void append_u32(std::vector<std::byte>& out, std::uint32_t value) {
    for (int shift = 24; shift >= 0; shift -= 8) {
        out.push_back(static_cast<std::byte>((value >> shift) & 0xffU));
    }
}

std::uint64_t read_u64(std::span<const std::byte> bytes, std::size_t offset) {
    std::uint64_t value = 0;
    for (std::size_t i = 0; i < 8; ++i) {
        value = (value << 8U) | as_u8(bytes[offset + i]);
    }
    return value;
}

std::uint32_t read_u32(std::span<const std::byte> bytes, std::size_t offset) {
    std::uint32_t value = 0;
    for (std::size_t i = 0; i < 4; ++i) {
        value = (value << 8U) | as_u8(bytes[offset + i]);
    }
    return value;
}
} // namespace

Status encode_frame(const Frame& frame, std::vector<std::byte>& output) {
    if (frame.version != kProtocolVersion) {
        return Status::failure(ErrorCode::unsupported_version, "Unsupported protocol version");
    }
    if (frame.payload.size() > kMaxPayloadSize ||
        frame.payload.size() > static_cast<std::size_t>(std::numeric_limits<std::uint32_t>::max())) {
        return Status::failure(ErrorCode::payload_too_large, "Frame payload exceeds limit");
    }

    const auto type = static_cast<std::uint8_t>(frame.type);
    if (type < static_cast<std::uint8_t>(FrameType::control) ||
        type > static_cast<std::uint8_t>(FrameType::encrypted_message)) {
        return Status::failure(ErrorCode::invalid_argument, "Unknown frame type");
    }

    output.clear();
    output.reserve(kFrameHeaderSize + frame.payload.size());
    output.insert(output.end(), kMagic.begin(), kMagic.end());
    output.push_back(static_cast<std::byte>(frame.version));
    output.push_back(static_cast<std::byte>(type));
    append_u64(output, frame.sequence);
    append_u32(output, static_cast<std::uint32_t>(frame.payload.size()));
    output.insert(output.end(), frame.payload.begin(), frame.payload.end());
    return Status::success();
}

DecodeResult decode_frame(std::span<const std::byte> input) {
    DecodeResult result{};
    if (input.size() < kFrameHeaderSize) {
        result.status = Status::failure(ErrorCode::malformed_frame, "Frame header is truncated");
        return result;
    }
    for (std::size_t i = 0; i < kMagic.size(); ++i) {
        if (input[i] != kMagic[i]) {
            result.status = Status::failure(ErrorCode::malformed_frame, "Invalid frame magic");
            return result;
        }
    }

    const auto version = as_u8(input[4]);
    if (version != kProtocolVersion) {
        result.status = Status::failure(ErrorCode::unsupported_version, "Unsupported protocol version");
        return result;
    }

    const auto raw_type = as_u8(input[5]);
    if (raw_type < static_cast<std::uint8_t>(FrameType::control) ||
        raw_type > static_cast<std::uint8_t>(FrameType::encrypted_message)) {
        result.status = Status::failure(ErrorCode::malformed_frame, "Unknown frame type");
        return result;
    }

    const auto payload_size = static_cast<std::size_t>(read_u32(input, 14));
    if (payload_size > kMaxPayloadSize || input.size() != kFrameHeaderSize + payload_size) {
        result.status = Status::failure(ErrorCode::malformed_frame, "Invalid frame payload length");
        return result;
    }

    result.frame.version = version;
    result.frame.type = static_cast<FrameType>(raw_type);
    result.frame.sequence = read_u64(input, 6);
    result.frame.payload.assign(input.begin() + static_cast<std::ptrdiff_t>(kFrameHeaderSize),
                                input.end());
    result.status = Status::success();
    return result;
}

bool supports_transport(const DeviceCapabilities& capabilities, TransportKind kind) noexcept {
    switch (kind) {
        case TransportKind::lan: return capabilities.lan;
        case TransportKind::wifi_direct: return capabilities.wifi_direct;
        case TransportKind::wifi_aware: return capabilities.wifi_aware;
        case TransportKind::bluetooth_signaling: return capabilities.bluetooth_le;
        case TransportKind::lora_signaling: return capabilities.lora;
    }
    return false;
}

} // namespace nexora
