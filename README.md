# NEXORA-RELAY-OS

A free, offline-first decentralized communication network for voice, video, messaging, and device-to-device connectivity.

## Project principles
- Direct encrypted peer-to-peer communication first; authenticated relay fallback.
- No mandatory internet, cloud account, phone number, paid API, or Docker.
- Relays forward opaque encrypted traffic and must not access message or media plaintext.
- Detect hardware and OS capabilities at runtime; never simulate unsupported radios.
- Buildable native core, Android client, and desktop relay as separate components.

## Repository map
- [Project status](PROJECT_STATUS.md)
- [Roadmap](ROADMAP.md)
- [Build guide](BUILD.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Threat model](docs/THREAT_MODEL.md)
- [Testing strategy](docs/TESTING.md)
- [Native C++20 core](native/)

## Current implementation
The initial C++20 core includes a bounded binary frame codec, protocol version/type validation, a capability model, and host unit tests. It is framing infrastructure only: **it does not yet provide encryption, authentication, sockets, voice, or relay forwarding**.

Build the native core:

```sh
cmake -S native -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Status
Work is being developed on `feat/relay-foundation`. The default `main` branch has not been changed. See [PROJECT_STATUS.md](PROJECT_STATUS.md) for verified implementation and test status.

## License
Apache License 2.0. See [LICENSE](LICENSE).
