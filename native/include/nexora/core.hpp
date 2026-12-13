#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nexora {

inline constexpr std::uint8_t kProtocolVersion = 1;
inline constexpr std::size_t kFrameHeaderSize = 18;
inline constexpr std::size_t kMaxPayloadSize = 64U * 1024U;

enum class ErrorCode {
    ok = 0,
    invalid_argument,
    malformed_frame,
    unsupported_version,
    payload_too_large,
    transport_unavailable,
    permission_denied,
    timeout,
    internal_error
};

struct Status {
    ErrorCode code{ErrorCode::ok};
    std::string message{};

    [[nodiscard]] bool ok() const noexcept { return code == ErrorCode::ok; }
    static Status success() { return {}; }
    static Status failure(ErrorCode code, std::string message) {
        return Status{code, std::move(message)};
    }
};

enum class FrameType : std::uint8_t {
    control = 1,
    encrypted_media = 2,
    encrypted_message = 3
};

struct Frame {
    std::uint8_t version{kProtocolVersion};
    FrameType type{FrameType::control};
    std::uint64_t sequence{0};
    std::vector<std::byte> payload{};
};

struct DecodeResult {
    Status status{};
    Frame frame{};
};

[[nodiscard]] Status encode_frame(const Frame& frame, std::vector<std::byte>& output);
[[nodiscard]] DecodeResult decode_frame(std::span<const std::byte> input);

enum class TransportKind {
    lan,
    wifi_direct,
    wifi_aware,
    bluetooth_signaling,
    lora_signaling
};

struct DeviceCapabilities {
    bool lan{false};
    bool wifi_direct{false};
    bool wifi_aware{false};
    bool bluetooth_le{false};
    bool lora{false};
    bool microphone{false};
    bool camera{false};
};

[[nodiscard]] bool supports_transport(const DeviceCapabilities& capabilities,
                                      TransportKind kind) noexcept;

} // namespace nexora
