# Roadmap

## M0 — Repository and architecture foundation
- [x] Inspect repository baseline and license.
- [x] Create an isolated feature branch.
- [x] Document system boundaries and threat model.
- [x] Add cross-platform CI baseline.

## M1 — Native core foundation
- [x] C++20 core library and CMake build.
- [x] Typed result/error model.
- [ ] Structured logging with secret redaction.
- [x] Device capability model.
- [x] Transport interface and deterministic loopback transport.
- [x] Unit tests for frame codec, capability flags, transport lifecycle, queue overflow, and delivery.
- [ ] Sanitizer and fuzz-test configuration.
- [ ] JNI boundary design and Android Gradle skeleton.

## M2 — Identity, discovery and secure direct channel
- [x] TCP stream transport with bounded frame allocation and explicit timeouts.
- [x] libsodium dependency integration for Windows and Ubuntu CI (new run must pass).
- [x] Ed25519 identity generation, signing, verification, and BLAKE2b-256 fingerprint.
- [ ] OS-protected identity persistence and key rotation.
- [ ] QR/manual fingerprint verification and trusted-peer store.
- [ ] LAN discovery with mDNS.
- [ ] Authenticated ephemeral key agreement with transcript binding and forward secrecy.
- [ ] Directional session-key derivation and AEAD channel.
- [ ] Replay protection and rekeying.
- [ ] Android permission and foreground-service handling.
- [ ] Two-process/two-device LAN security acceptance tests.

## M3 — Direct voice
- [ ] Integrate a maintained Opus implementation.
- [ ] Audio capture/playback abstraction.
- [ ] Jitter buffer, packet-loss concealment, echo-control integration.
- [ ] Two-device LAN voice acceptance test.

## M4 — Local relay
- [ ] Windows and Linux relay service.
- [ ] Authenticated relay registration.
- [ ] Opaque encrypted packet forwarding.
- [ ] Peer/route limits, quotas, and abuse controls.
- [ ] Relay-assisted voice acceptance test.

## M5 — Offline messaging
- [ ] Encrypted local message store.
- [ ] Idempotent store-and-forward queue.
- [ ] Delivery receipts and expiration.
- [ ] Contact verification and key rotation.

## M6 — Video and conferences
- [ ] Camera pipeline and hardware codec capability detection.
- [ ] Adaptive video profile.
- [ ] Group call topology and bandwidth controls.
- [ ] Screen sharing only with explicit OS consent.

## M7 — Additional transports and resilient routing
- [ ] Wi-Fi Direct adapter.
- [ ] Wi-Fi Aware adapter where supported.
- [ ] BLE discovery/signaling adapter.
- [ ] Optional LoRa emergency-text adapter.
- [ ] Optional cellular sidelink adapter only through authorized vendor/hardware interfaces.
- [ ] Multi-hop routing with loop prevention and bounded hop count.

## M8 — Hardening and release
- [ ] Security review and fuzzing.
- [ ] Battery, latency, bandwidth, and load benchmarks.
- [ ] Android, Windows, and Linux packaging.
- [ ] SBOM, dependency notices, reproducible build notes.
- [ ] Signed release artifacts and upgrade/rollback procedure.

A milestone is not complete merely because its documentation exists. Each item requires implementation and test evidence.
