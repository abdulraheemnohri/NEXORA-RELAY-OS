# Project Status

**Project:** NEXORA RELAY OS  
**Current milestone:** M1 — native core and transport test foundation  
**Working branch:** `feat/relay-foundation`

## Verified repository baseline
- Public repository with Apache-2.0 license.
- Default branch: `main`.
- Initial commit contained `README.md` and `LICENSE`; no application source or build system was present.
- Work is isolated on `feat/relay-foundation`; `main` has not been modified.

## Implemented on this branch
- Architecture, roadmap, build plan, test strategy, and threat model.
- C++20 native core CMake project.
- Bounded binary frame encoder/decoder with protocol version, type, sequence, length validation, and 64 KiB payload limit.
- Runtime transport capability model.
- Transport lifecycle interface: open, close, send, receive, state.
- Deterministic in-process loopback transport with bounded queue, frame validation, idempotent open, and queue cleanup on close.
- Native unit tests for frame codec, capability detection, transport lifecycle, queue overflow, and round-trip delivery.
- Windows + Ubuntu GitHub Actions workflow.

## Verification status
- Earlier locally reconstructed native core test: passed with GNU C++ 14.2.0 and CMake (1/1).
- New transport implementation and its expanded CMake test suite have been committed to this branch.
- The exact current branch checkout and GitHub Actions result still require execution/verification; do not treat the earlier local test as proof of this new transport slice.
- Android build, real LAN sockets, radio discovery, encryption handshake, voice, relay forwarding, messaging UI, and video are not implemented.

## Important limitations
- Loopback is an in-process test transport only; it does not communicate between processes or devices.
- Frame encoding is framing only; it does not encrypt or authenticate.
- No cryptographic identity, key exchange, replay protection, or secure session exists yet.
- No Android Gradle project, desktop relay service, APK, installer, or release package exists yet.

## Next engineering sequence
1. Build and run the exact native branch in CI.
2. Add a real socket transport with explicit bind/connect timeouts and bounded I/O.
3. Select and integrate maintained cryptographic primitives and an authenticated session protocol; no custom cryptography.
4. Add authenticated peer identity and replay protection.
5. Add LAN discovery and Android/JNI integration after dependency and platform review.
6. Add Opus audio pipeline and relay fallback only after secure transport tests pass.

## Engineering constraints
- Direct peer-to-peer first; authenticated relay fallback.
- End-to-end encryption for message and media payloads.
- No mandatory internet, hosted backend, paid API, phone number, or Docker.
- Radio features must be capability-detected and permission-gated.
- BLE and LoRa are control/emergency-message transports, not voice-media transports.
- Do not claim multi-hop or cellular sidelink support until tested on real compatible hardware.
