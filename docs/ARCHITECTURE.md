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
- Android: Kotlin, Jetpack Compose, JNI, Room, Android Keystore, foreground call service.
- Desktop relay: C++20 service initially; platform-specific service wrappers for Windows and systemd on Linux.
- LAN discovery: mDNS implementation selected after dependency/license review.
- Voice codec: Opus.
- Cryptography: established, maintained libraries; Ed25519 identity signatures, X25519 key agreement, HKDF, and an AEAD such as ChaCha20-Poly1305. Prefer a maintained Noise implementation for session handshakes.
- Persistence: SQLite/Room for local state; relay does not persist plaintext content.

These are design targets, not claims that code already exists.

## 5. Network behavior
- Direct route is preferred when authenticated and healthy.
- Relay fallback is allowed only after peer consent and relay authentication.
- Multi-hop is a later capability and must use bounded hop count, route expiry, loop prevention, and per-node quotas.
- A local relay cannot bridge geographically separated networks without an actual physical/network path.
- QUIC is suitable for reliable streams and some datagram use cases, but real-time media transport must be measured; do not assume QUIC is always lower latency than UDP.
- BLE and LoRa carry discovery/control/emergency text only, not normal real-time voice/video.

## 6. Platform constraints
Android radio and background execution behavior varies by API level and device vendor. Wi-Fi Aware, Wi-Fi Direct, BLE scanning, multicast, and background services require capability and permission checks. 5G sidelink/PC5 is not a normal third-party Android API and requires compatible modem, firmware, carrier/regulatory support, and authorized vendor interfaces.

## 7. Initial vertical slice
1. Build native core on Windows/Linux.
2. Add deterministic unit tests for peer identity, framing, and transport lifecycle.
3. Add a loopback transport test.
4. Add LAN discovery and authenticated direct data channel.
5. Add Opus voice only after the encrypted data path is stable.
6. Add relay forwarding after direct calls pass acceptance tests.
