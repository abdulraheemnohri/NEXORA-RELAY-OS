# NEXORA-RELAY-OS

A free, offline-first decentralized communication network for voice, video, messaging, and device-to-device connectivity.

## Project principles
- Direct peer-to-peer first, with authenticated relay fallback planned.
- No mandatory internet account, phone number, paid API, hosted backend, or Docker.
- Relays must forward opaque encrypted traffic only after end-to-end security is implemented.
- Detect hardware and OS capabilities at runtime; never simulate unsupported radios.
- Android client, native core, and desktop relay are separate components.

## Current native implementation
- C++20 frame codec with strict protocol, type, sequence, length, and 64 KiB payload validation.
- Runtime transport capability model.
- Bounded in-process loopback transport for deterministic tests.
- Cross-platform TCP stream adapter for Windows and POSIX hosts: listen, accept, connect, framed send/receive, and timeout handling.
- CMake test targets for frame codec, loopback lifecycle, and localhost TCP integration.

**Security warning:** the TCP adapter is not encrypted or authenticated. Do not use it for private communications yet. No peer identity, secure key exchange, replay protection, NAT traversal, voice, or relay forwarding is implemented.

## Build native core

Requirements: CMake 3.25+, C++20 compiler, and Git.

```sh
cmake -S native -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Windows with Visual Studio:

```powershell
cmake -S native -B build -A x64
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure
```

## Repository map
- [Project status](PROJECT_STATUS.md)
- [Roadmap](ROADMAP.md)
- [Build guide](BUILD.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Threat model](docs/THREAT_MODEL.md)
- [Testing strategy](docs/TESTING.md)
- [Native C++20 core](native/)

## Platform status
Android app/JNI, Windows/Linux relay service, LAN discovery, end-to-end encryption, Opus voice, offline messaging, and video are not implemented yet. No APK or installer is available.

## Development branch
Work is isolated on `feat/relay-foundation`; `main` remains unchanged. See [PROJECT_STATUS.md](PROJECT_STATUS.md) for the current verification state.

## License
Apache License 2.0. See [LICENSE](LICENSE).
