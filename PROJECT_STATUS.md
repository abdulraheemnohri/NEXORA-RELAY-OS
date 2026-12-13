# Project Status

**Project:** NEXORA RELAY OS  
**Current milestone:** M1 — native core foundation (initial slice implemented)  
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
- Runtime transport capability model (capabilities are data, not assumed hardware support).
- Native unit tests.
- Windows + Ubuntu GitHub Actions workflow.

## Verification
- Local host build: **passed** with GNU C++ 14.2.0 and CMake.
- CTest: **1/1 test passed**.
- GitHub Actions: no workflow run was returned for the latest branch commit at inspection time; CI is therefore **not yet remotely verified**.
- Android build, radio discovery, encryption handshake, voice, relay, messaging, and video are **not implemented yet**.

## Current limitations
- Frame codec is framing only. It does not encrypt, authenticate, or provide a network socket.
- No direct transport adapter exists yet.
- No key generation/session protocol exists yet.
- No Android Gradle project or desktop service exists yet.
- No APK, Windows installer, or Linux package exists yet.

## Next milestone
M1 completion: add native transport lifecycle interfaces and deterministic loopback tests, add CI verification, then create the Android/JNI project skeleton. M2 begins only after the native core and build pipeline are stable.

## Engineering constraints
- Direct peer-to-peer first; authenticated relay fallback.
- End-to-end encryption for message and media payloads.
- No mandatory internet, hosted backend, paid API, phone number, or Docker.
- Radio features must be capability-detected and permission-gated.
- BLE and LoRa are control/emergency-message transports, not voice-media transports.
- Do not claim multi-hop or cellular sidelink support until tested on real compatible hardware.
