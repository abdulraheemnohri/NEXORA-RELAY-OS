# Testing Strategy

## Test layers
- **Unit:** identity encoding, key lifecycle wrappers, framing, replay windows, route selection, limits, and state machines.
- **Integration:** loopback transport, LAN peer discovery, authenticated direct channel, relay forwarding, reconnect, and offline message delivery.
- **Platform:** Android permission denial/grant, foreground call service, audio route changes, process recreation, Windows service lifecycle, Linux systemd lifecycle.
- **Security:** malformed frames, replay, spoofed identity, unauthorized relay, oversized payload, resource exhaustion, route loops, downgrade attempts.
- **Performance:** setup latency, one-way audio latency, jitter, packet loss, CPU, memory, battery, and relay throughput.

## Acceptance rules
- A test must run against real implementation code, not a mock that reports success for an unsupported feature.
- Hardware-dependent tests must report device model, OS/API version, radio capability, and result.
- Network impairment tests should include latency, jitter, loss, disconnection, and route change.
- No release claim without recorded test output and artifact provenance.

## Initial CI target
1. Configure CMake.
2. Build native core.
3. Run CTest.
4. Run formatting/lint checks.
5. Run Android Gradle checks once the Android project exists.
