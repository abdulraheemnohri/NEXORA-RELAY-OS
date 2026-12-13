#include "nexora/tcp_transport.hpp"

#include <atomic>
#include <cstdlib>
#include <iostream>
#include <thread>

namespace {
int failures = 0;
void check(bool condition, const char* message) {
    if (!condition) { std::cerr << "FAIL: " << message << '\\n'; ++failures; }
}

void test_tcp_localhost_round_trip() {
    nexora::TcpTransport server;
    nexora::TcpTransport client;
    check(server.listen(0, "127.0.0.1").ok(), "bind ephemeral localhost port");
    const auto port = server.local_port();
    check(port != 0, "retrieve bound port");

    std::atomic<bool> accepted{false};
    std::thread accept_thread([&server, &accepted] {
        const auto status = server.accept(3000);
        accepted.store(status.ok());
        if (!status.ok()) std::cerr << "accept failed: " << status.message << '\\n';
    });
    const auto connected = client.connect("127.0.0.1", port, 3000);
    check(connected.ok(), "connect localhost client");
    accept_thread.join();
    check(accepted.load(), "server accepts client");
    check(client.connected() && server.connected(), "both TCP endpoints connected");

    nexora::Frame frame{};
    frame.type = nexora::FrameType::encrypted_message;
    frame.sequence = 987654;
    frame.payload = {std::byte{0x41}, std::byte{0x42}, std::byte{0x43}};
    check(client.send(frame, 2000).ok(), "send framed TCP payload");
    const auto received = server.receive(2000);
    check(received.status.ok() && received.has_frame, "receive framed TCP payload");
    check(received.frame.sequence == frame.sequence, "preserve TCP frame sequence");
    check(received.frame.payload == frame.payload, "preserve TCP frame payload");
    check(client.close().ok() && server.close().ok(), "close TCP endpoints");
}

void test_accept_timeout() {
    nexora::TcpTransport server;
    check(server.listen(0, "127.0.0.1").ok(), "listen for timeout test");
    const auto result = server.accept(30);
    check(result.code == nexora::ErrorCode::timeout, "accept timeout is reported");
}
}

int main() {
    test_tcp_localhost_round_trip();
    test_accept_timeout();
    if (failures != 0) {
        std::cerr << failures << " test(s) failed\\n";
        return EXIT_FAILURE;
    }
    std::cout << "All NEXORA TCP transport tests passed\\n";
    return EXIT_SUCCESS;
}
