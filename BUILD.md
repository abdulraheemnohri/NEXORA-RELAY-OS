# Build Guide (planned baseline)

## Prerequisites
- CMake 3.25 or newer.
- A C++20 compiler (MSVC on Windows, Clang or GCC on Linux).
- Git.
- Android Studio and Android SDK/NDK only for Android builds.

## Native core
The native project has not yet been added. Once M1 lands, the expected host workflow will be:

```sh
cmake -S native -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

These commands are a target workflow and are not currently runnable until the native CMake project is committed.

## Android
The Android Gradle project has not yet been added. No APK is available at this stage.

## Offline build policy
Pin dependencies, document exact versions and licenses, provide a dependency cache/vendor strategy where licenses permit, and make network access unnecessary after dependencies are provisioned.
