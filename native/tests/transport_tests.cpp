#include "nexora/transport.hpp"

#include <cstdlib>
#include <iostream>

namespace {
int failures = 0;
void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

void test_lifecycle_and_round_trip() {
    nexora::LoopbackTransport transport;
    check(transport.state() == nexora::TransportState::closed, "starts closed");
    check(transport.open().ok(), "opens");
    check(transport.open().ok(), "open is idempotent");

    nexora::Frame frame{};
    frame.type = nexora::FrameType::encrypted_message;
    frame.sequence = 42;
    frame.payload = {std::byte{0x10}, std::byte{0x20}};

    check(transport.send(frame).ok(), "send while open");
    auto received = transport.receive();
    check(received.status.ok() && received.has_frame, "receive queued frame");
    check(received.frame.sequence == 42, "preserves sequence");
    check(received.frame.payload == frame.payload, "preserves payload");

    auto empty = transport.receive();
    check(empty.status.ok() && !empty.has_frame, "empty queue is not an error");
    check(transport.close().ok(), "closes");
    check(transport.state() == nexora::TransportState::closed, "closed state");
    check(transport.send(frame).code == nexora::ErrorCode::transport_unavailable,
          "rejects send while closed");
}

void test_queue_limit_and_close_clears_queue() {
    nexora::LoopbackTransport transport(1);
    check(transport.open().ok(), "opens bounded transport");
    nexora::Frame frame{};
    check(transport.send(frame).ok(), "first queued frame");
    check(transport.send(frame).code == nexora::ErrorCode::transport_unavailable,
          "rejects overflow");
    check(transport.close().ok(), "close clears queue");
    check(transport.queued_frames() == 0, "queue cleared");
}
}

int main() {
    test_lifecycle_and_round_trip();
    test_queue_limit_and_close_clears_queue();
    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "All NEXORA transport tests passed\n";
    return EXIT_SUCCESS;
}
