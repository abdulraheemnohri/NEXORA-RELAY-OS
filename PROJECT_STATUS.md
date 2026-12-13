# Project Status

**Project:** NEXORA RELAY OS
**Current milestone:** M2 — native identity primitive implemented; authenticated pairing and secure sessions pending
**Working branch:** feat/relay-foundation

## Implemented on this branch
- C++20 native core and bounded frame codec (18-byte header, version/type/sequence/length checks, 64 KiB maximum payload).
- Runtime transport capability model.
- Transport lifecycle interface and deterministic bounded loopback transport.
- Cross-platform TCP stream adapter for Windows and POSIX hosts with bounded frame allocation and timeouts.
- libsodium-backed Ed25519 device identity generation, detached signing, signature verification, and BLAKE2b-256 public-key fingerprints.
- Identity secret-key memory wiping on object destruction and move.
- Core, loopback, TCP localhost, and identity unit-test targets.
- Cross-platform GitHub Actions workflow for Windows and Ubuntu with libsodium dependency provisioning.

## Verification
- GitHub Actions run #27 passed on both Windows and Ubuntu for the prior native TCP baseline.
- The new libsodium identity implementation and dependency workflow are committed; the updated cross-platform CI run is pending.
- Identity tests cover key generation, valid signature verification, altered-message rejection, altered-signature rejection, and fingerprint stability/key distinction.
- No Android APK or real two-device acceptance result exists.

## Security and functional limitations
- The identity primitive does not itself authenticate a network peer. No remote pairing/trust workflow exists yet.
- No authenticated ephemeral key agreement, transcript-bound handshake, session key derivation, AEAD data channel, replay window, key persistence, or revocation flow is implemented.
- Identity secret keys are process-memory-only; Android Keystore and desktop OS-protected storage adapters are pending.
- TCP is raw transport only. It provides neither peer identity nor end-to-end encryption, authentication, replay protection, NAT traversal, or relay functionality.
- The TCP adapter is single-I/O-thread per instance; callers must serialize access.
- The localhost test validates same-machine TCP framing only, not Wi-Fi connectivity across two phones.
- mDNS discovery, Android/JNI, Opus voice, desktop relay service, offline messaging, and video remain pending.

## Next engineering sequence
1. Verify libsodium integration and identity tests on Windows and Ubuntu.
2. Implement a reviewed authenticated ephemeral handshake with transcript binding and explicit fingerprint confirmation.
3. Derive directional session keys and implement authenticated encryption, sequence/replay protection, and key erasure.
4. Add OS-protected key persistence, pairing/revocation, and two-process LAN integration tests.
5. Add mDNS discovery and Android/JNI platform integration.
6. Add Opus voice only after secure sessions and two-device acceptance tests pass.

## Project constraints
- Direct peer-to-peer first; authenticated relay fallback.
- No mandatory internet, hosted backend, paid API, phone number, or Docker.
- Radio features must be capability-detected and permission-gated.
- BLE and LoRa are control/emergency-text transports, not voice-media transports.
- Do not claim multi-hop or cellular sidelink support until tested on compatible hardware.
