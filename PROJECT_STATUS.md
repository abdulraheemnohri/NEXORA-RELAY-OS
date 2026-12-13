# Project Status

**Project:** NEXORA RELAY OS  
**Current milestone:** M0 — repository and architecture foundation  
**Branch:** `feat/relay-foundation`

## Verified repository baseline
- Repository is accessible and Apache-2.0 licensed.
- Default branch is `main`.
- The initial commit contains only `README.md` and `LICENSE`.
- No application source, build system, CI workflow, tests, or release artifacts were found in the initial commit.

## Status
| Area | State | Evidence |
|---|---|---|
| Repository baseline | Complete | Initial commit inspected |
| Architecture specification | In progress | Added in this branch |
| Threat model | In progress | Added in this branch |
| Native core | Not started | No source yet |
| Android client | Not started | No Gradle project yet |
| Desktop relay | Not started | No service implementation yet |
| CI and tests | Not started | No workflow yet |
| APK / installers | Not started | No release artifacts |

## Engineering constraints
- Direct peer-to-peer first; authenticated relay fallback.
- End-to-end encryption for message and media payloads.
- No mandatory internet, hosted backend, paid API, phone number, or Docker.
- Radio features must be capability-detected and permission-gated.
- BLE and LoRa are control/emergency-message transports, not voice-media transports.
- Do not claim multi-hop or cellular sidelink support until tested on real compatible hardware.

## Next milestone
M1 — native core foundation: define stable C++20 interfaces, build a host-testable core, add unit tests, and establish Android JNI integration without introducing an unverified voice stack.
