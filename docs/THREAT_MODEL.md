# Threat Model

## Assets
- Device identity private keys.
- Session keys.
- Voice, video, and message plaintext.
- Contact relationships and local message history.
- Relay authorization and routing state.

## Adversaries
- Untrusted nearby devices advertising fake identities.
- Malicious or compromised relay nodes.
- Passive network observers.
- Active packet injectors, replayers, and traffic disruptors.
- Malicious local applications with excessive permissions.

## Security objectives
- Authenticate peers before exchanging sensitive payloads.
- Keep media and message content end-to-end encrypted.
- Prevent replay and downgrade attacks.
- Limit relay abuse and resource exhaustion.
- Minimize stored metadata and protect local key material.
- Make relay participation explicit and revocable.

## Required controls
- Use maintained cryptographic libraries and protocol implementations; no custom cryptographic primitives.
- Verify identity fingerprints during pairing or provide a clear out-of-band verification flow.
- Use authenticated key agreement, transcript binding, key separation, and forward-secret sessions.
- Enforce sequence numbers/nonces and replay windows.
- Apply strict frame size, rate, peer-count, hop-count, and queue limits.
- Validate all untrusted packet fields before allocation or state mutation.
- Store private keys using Android Keystore or OS-protected key storage where available.
- Redact secrets and message contents from logs.
- Require explicit consent before enabling relay mode, microphone, camera, screen sharing, or location.
- Support device revocation and session invalidation.

## Known limitations
End-to-end encryption does not hide all traffic metadata. Discovery may reveal presence. Local radio links can be jammed or blocked. A compromised endpoint can access its own plaintext. Emergency broadcasts are not guaranteed delivery and are not a substitute for public emergency services.

## Release gate
A security review, dependency/license review, malformed-packet testing, and key lifecycle tests are required before a stable release.
