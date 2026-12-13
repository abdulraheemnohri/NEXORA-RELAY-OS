# Project Status

**Project:** NEXORA RELAY OS  
**Current milestone:** M2 — TCP transport foundation (LAN discovery and security pending)  
**Working branch:** `feat/relay-foundation`

## Implemented on this branch
- C++20 native core and bounded frame codec (18-byte header, version/type/sequence/length checks, 64 KiB maximum payload).
- Runtime transport capability model.
- Transport lifecycle interface and deterministic bounded loopback transport.
- Cross-platform TCP stream adapter for Windows and POSIX hosts: bind/listen, accept with timeout, connect with timeout, framed send/receive with bounded frame allocation, and socket close.
- TCP localhost integration test plus core and loopback tests.
- Windows and Ubuntu GitHub Actions workflow.
- Architecture, threat model, build instructions, and milestone roadmap.

## Verification
- Earlier reconstructed local native core test passed (1/1), before TCP was added.
- The current TCP implementation and three-suite CMake test configuration have been committed.
- Current branch CI result has not yet been confirmed. Do not treat this slice as remotely verified until the latest workflow run completes successfully on both Windows and Ubuntu.
- No Android APK or real two-device acceptance result exists.

## Security and functional limitations
- TCP is a raw transport only. It provides neither peer identity nor end-to-end encryption, authentication, replay protection, NAT traversal, or relay functionality.
- Do not send private messages, credentials, or voice payloads over this transport until a secure authenticated session layer is implemented and reviewed.
- The TCP adapter is single-I/O-thread per instance; callers must serialize access.
- The localhost test validates same-machine TCP framing only, not Wi-Fi connectivity across two phones.
- mDNS discovery, Android/JNI, Opus voice, desktop relay service, offline messaging, and video remain pending.

## Next engineering sequence
1. Confirm current Windows and Ubuntu CI results and fix any verified failures.
2. Add maintained cryptographic library and authenticated key agreement, identity verification, replay protection, and session key lifecycle.
3. Add mDNS LAN discovery and two-device integration tests.
4. Add Android Kotlin/Gradle/JNI client with runtime permission and foreground-service handling.
5. Add Opus audio only after the authenticated data channel passes security and two-device acceptance tests.
6. Implement authenticated relay registration and opaque encrypted packet forwarding.

## Project constraints
- Direct peer-to-peer first; authenticated relay fallback.
- No mandatory internet, hosted backend, paid API, phone number, or Docker.
- Radio features must be capability-detected and permission-gated.
- BLE and LoRa are control/emergency-text transports, not voice-media transports.
- Do not claim multi-hop or cellular sidelink support until tested on compatible hardware.
