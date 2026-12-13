# Testing Strategy

## Test layers
- **Unit:** frame validation, capability flags, transport lifecycle, queue limits, replay windows, route selection, and state machines.
- **Integration:** loopback transport, localhost TCP client/server framing, LAN peer discovery, authenticated direct channel, relay forwarding, reconnect, and offline message delivery.
- **Platform:** Android permission denial/grant, foreground call service, audio route changes, process recreation, Windows service lifecycle, Linux systemd lifecycle.
- **Security:** malformed frames, replay, spoofed identity, unauthorized relay, oversized payload, resource exhaustion, route loops, downgrade attempts.
- **Performance:** setup latency, one-way audio latency, jitter, packet loss, CPU, memory, battery, and relay throughput.

## Implemented tests
- Frame codec round-trip, truncated frame rejection, invalid magic rejection.
- Capability detection does not assume unsupported Wi-Fi Aware.
- Loopback transport open/close, send/receive, queue overflow, and queue cleanup.
- TCP localhost listener/client connection, framed payload delivery, and accept timeout.

## Acceptance rules
- Tests must run against real implementation code, not a mock that reports success for an unsupported feature.
- Hardware-dependent tests must report device model, OS/API version, radio capability, and result.
- Network impairment tests should include latency, jitter, loss, disconnection, and route change.
- A localhost test is not proof of cross-device Wi-Fi connectivity.
- A TCP test is not proof of authenticated or encrypted communication.
- No release claim without recorded test output and artifact provenance.

## CI target
1. Configure CMake on Windows and Ubuntu.
2. Build the native core and all test executables.
3. Run CTest.
4. Add formatting, sanitizers, fuzzing, and Android Gradle checks as those targets are implemented.
