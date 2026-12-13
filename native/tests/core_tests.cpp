#include "nexora/core.hpp"

#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
int failures = 0;

void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

void test_frame_round_trip() {
    nexora::Frame input{};
    input.type = nexora::FrameType::encrypted_message;
    input.sequence = 0x0102030405060708ULL;
    input.payload = {std::byte{0x01}, std::byte{0x02}, std::byte{0xff}};

    std::vector<std::byte> wire;
    const auto encoded = nexora::encode_frame(input, wire);
    check(encoded.ok(), "encode valid frame");
    const auto decoded = nexora::decode_frame(wire);
    check(decoded.status.ok(), "decode valid frame");
    check(decoded.frame.sequence == input.sequence, "preserve sequence");
    check(decoded.frame.type == input.type, "preserve frame type");
    check(decoded.frame.payload == input.payload, "preserve payload");
}

void test_rejects_truncated_frame() {
    const std::vector<std::byte> wire{std::byte{'N'}, std::byte{'X'}};
    const auto decoded = nexora::decode_frame(wire);
    check(decoded.status.code == nexora::ErrorCode::malformed_frame,
          "reject truncated frame");
}

void test_rejects_bad_magic() {
    std::vector<std::byte> wire(nexora::kFrameHeaderSize, std::byte{0});
    const auto decoded = nexora::decode_frame(wire);
    check(decoded.status.code == nexora::ErrorCode::malformed_frame,
          "reject invalid magic");
}

void test_transport_capabilities() {
    nexora::DeviceCapabilities caps{};
    caps.lan = true;
    caps.bluetooth_le = true;
    check(nexora::supports_transport(caps, nexora::TransportKind::lan), "LAN capability");
    check(nexora::supports_transport(caps, nexora::TransportKind::bluetooth_signaling),
          "BLE signaling capability");
    check(!nexora::supports_transport(caps, nexora::TransportKind::wifi_aware),
          "do not invent unsupported Wi-Fi Aware capability");
}
} // namespace

int main() {
    test_frame_round_trip();
    test_rejects_truncated_frame();
    test_rejects_bad_magic();
    test_transport_capabilities();
    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "All NEXORA core tests passed\n";
    return EXIT_SUCCESS;
}
