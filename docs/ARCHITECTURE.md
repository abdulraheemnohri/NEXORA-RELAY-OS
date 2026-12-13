# Architecture

## 1. Goals
NEXORA RELAY OS provides local-first voice, messaging, and later video communication between supported devices. It prefers direct peer connections and uses relays only when a reachable route requires them.

## 2. Trust boundaries
- Endpoints own identity keys and decrypt application payloads.
- Relays authenticate peers and forward opaque encrypted frames.
- Discovery advertisements are untrusted hints, never proof of identity.
- Network metadata (addresses, timing, packet sizes) may remain visible to relays and must be minimized where practical.
- User consent is required before a device participates as a relay.

## 3. Logical layers
1. **Platform adapters:** Android Wi-Fi/LAN/Bluetooth APIs; Windows and Linux network interfaces.
2. **Discovery:** mDNS on LAN first; Wi-Fi Aware, Wi-Fi Direct, and BLE adapters added only with verified OS/hardware support.
3. **Identity and session:** long-term device identity, authenticated key agreement, session keys, replay protection.
4. **Transport:** direct datagram/stream channels with explicit MTU, timeout, congestion, and fallback behavior.
5. **Routing and relay:** direct-first route selection, authenticated relay registration, bounded hops, loop prevention, quotas.
6. **Media and messaging:** Opus audio first; video later; encrypted message store-and-forward.
7. **Applications:** Android client and optional desktop administration tools.

## 4. Initial implementation choices
- Native core: C++20 + CMake, host-buildable and testable without Android.
- Android target: Kotlin, Jetpack Compose, JNI, Room, Android Keystore, foreground call service.
- Desktop relay target: C++20 service initially; platform-specific service wrappers for Windows and systemd on Linux.
- LAN discovery: mDNS implementation selected after dependency/license review.
- Voice codec: Opus.
- Cryptography: libsodium for established primitives. Ed25519 identity signatures and BLAKE2b-256 public-key fingerprints are implemented. The authenticated handshake, ephemeral key agreement, transcript binding, AEAD session and replay protection remain pending. No custom cryptographic primitives.
- Persistence target: SQLite/Room for local state; relay does not persist plaintext content.

These are design targets unless explicitly listed as implemented below.

## 5. Implemented native slice
- C++20 frame encoder/decoder with protocol version, frame type, sequence, exact payload-length validation, and a 64 KiB maximum payload.
- Runtime capability data model.
- Transport lifecycle interface.
- Bounded in-process loopback transport that serializes and validates frames, supports open/close/send/receive, and clears its queue on close.
- Cross-platform TCP stream adapter with bounded frame reads/writes and explicit timeouts.
- libsodium-backed Ed25519 identity generation, detached signing, verification, and BLAKE2b-256 public-key fingerprinting. Secret-key memory is wiped when the identity object is destroyed or moved.

The loopback adapter is a deterministic test tool. It does not open sockets or connect separate processes/devices. The frame codec and raw TCP adapter are not encryption or authentication. Identity signatures are cryptographic primitives, not a complete peer-authentication protocol.

## 6. Network behavior
- Direct route is preferred when authenticated and healthy.
- Relay fallback is allowed only after peer consent and relay authentication.
- Multi-hop is a later capability and must use bounded hop count, route expiry, loop prevention, and per-node quotas.
- A local relay cannot bridge geographically separated networks without an actual physical/network path.
- QUIC may suit reliable streams and some datagram use cases, but real-time media transport must be measured.
- BLE and LoRa carry discovery/control/emergency text only, not normal real-time voice/video.

## 7. Platform constraints
Android radio and background execution behavior varies by API level and device vendor. Wi-Fi Aware, Wi-Fi Direct, BLE scanning, multicast, and background services require capability and permission checks. 5G sidelink/PC5 is not a normal third-party Android API and requires compatible modem, firmware, carrier/regulatory support, and authorized vendor interfaces.

## 8. Next vertical slice
1. Complete a reviewed authenticated ephemeral handshake with transcript binding and explicit fingerprint confirmation.
2. Derive directional session keys and implement authenticated encryption, replay protection, and key erasure.
3. Add OS-protected identity persistence, pairing/revocation, and two-process LAN tests.
4. Add mDNS discovery and Android JNI/Gradle project with permission-aware platform adapters.
5. Add Opus voice only after the encrypted data path passes acceptance tests.
6. Add relay forwarding after direct connections pass acceptance tests.
