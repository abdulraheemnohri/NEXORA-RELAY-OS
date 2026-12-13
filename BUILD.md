# Build Guide

## Prerequisites
- CMake 3.25 or newer.
- A C++20 compiler (MSVC on Windows, Clang or GCC on Linux).
- Git.
- Android Studio and Android SDK/NDK only for future Android builds.

## Native core (implemented)
Run from the repository root:

```sh
cmake -S native -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The native library currently contains the bounded frame codec, capability model, in-process loopback transport, and cross-platform TCP stream adapter. The TCP adapter is raw transport only and is not encrypted or authenticated. The test suite covers framing, capability flags, transport lifecycle, round-trip delivery, and queue limits.

## Windows (Visual Studio generator)
```powershell
cmake -S native -B build -A x64
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure
```

## Android
The Android Gradle project and JNI bridge have not yet been added. No APK is available at this stage.

## Offline build policy
Pin dependencies, document exact versions and licenses, provide a dependency cache/vendor strategy where licenses permit, and make network access unnecessary after dependencies are provisioned. No third-party runtime dependency is currently required by the native core.
