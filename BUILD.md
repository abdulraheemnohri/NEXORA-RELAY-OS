# Build Guide

## Prerequisites
- CMake 3.25 or newer.
- A C++20 compiler (MSVC on Windows, Clang or GCC on Linux).
- libsodium 1.0.18 or newer.
- Git.

## Debian / Ubuntu
Install the compiler, CMake, pkg-config and libsodium development files:

    sudo apt-get update
    sudo apt-get install -y build-essential cmake pkg-config libsodium-dev

Build and run tests from the repository root:

    cmake -S native -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

## Windows
Install Visual Studio 2022 C++ tools, CMake, and vcpkg. Set VCPKG_ROOT to the vcpkg installation directory, then run:

    vcpkg install libsodium:x64-windows
    cmake -S native -B build -A x64 -DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows
    cmake --build build --config Debug --parallel
    ctest --test-dir build -C Debug --output-on-failure

## Implemented native functionality
The native library contains the bounded frame codec, capability model, loopback and TCP transports, and an Ed25519 device-identity primitive backed by libsodium. Identity fingerprints are BLAKE2b-256 hashes of public keys. The current identity object keeps its secret key in process memory only and wipes it when destroyed or moved; persistent storage and OS-keystore integration are not implemented.

## Security boundary
Ed25519 identity generation, signing, verification, and public-key fingerprinting are implemented and unit-tested. This is not yet a peer handshake, trust/pairing workflow, key agreement, encrypted session, or replay-protection implementation. TCP remains unencrypted. Do not send private messages, credentials, or media over the current TCP adapter.

## Android
The Android Gradle project, JNI bridge, Android Keystore integration, and APK have not yet been added.

## Offline build policy
Provision and cache pinned dependencies before an offline build. The native build currently requires libsodium to be installed locally; no runtime service or hosted backend is required.
