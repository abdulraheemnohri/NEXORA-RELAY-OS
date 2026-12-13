cmake_minimum_required(VERSION 3.25)
project(nexora_relay_core VERSION 0.1.0 LANGUAGES CXX)

option(NEXORA_BUILD_TESTS "Build native core tests" ON)

if(WIN32)
    find_package(unofficial-sodium CONFIG REQUIRED)
    set(NEXORA_SODIUM_TARGET unofficial-sodium::sodium)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)
    set(NEXORA_SODIUM_TARGET PkgConfig::SODIUM)
endif()

add_library(nexora_core
    src/core.cpp
    src/transport.cpp
    src/tcp_transport.cpp
    src/identity.cpp
)
add_library(Nexora::Core ALIAS nexora_core)
target_include_directories(nexora_core PUBLIC include)
target_compile_features(nexora_core PUBLIC cxx_std_20)
if(WIN32)
    target_link_libraries(nexora_core PRIVATE unofficial-sodium::sodium)
else()
    target_link_libraries(nexora_core PRIVATE PkgConfig::SODIUM)
endif()
set_target_properties(nexora_core PROPERTIES CXX_EXTENSIONS OFF)

if(WIN32)
    target_link_libraries(nexora_core PRIVATE ws2_32)
endif()

if(MSVC)
    target_compile_options(nexora_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(nexora_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
endif()

if(NEXORA_BUILD_TESTS)
    enable_testing()
    add_executable(nexora_core_tests tests/core_tests.cpp)
    target_link_libraries(nexora_core_tests PRIVATE Nexora::Core)
    target_compile_features(nexora_core_tests PRIVATE cxx_std_20)
    add_test(NAME nexora_core_tests COMMAND nexora_core_tests)

    add_executable(nexora_transport_tests tests/transport_tests.cpp)
    target_link_libraries(nexora_transport_tests PRIVATE Nexora::Core)
    target_compile_features(nexora_transport_tests PRIVATE cxx_std_20)
    add_test(NAME nexora_transport_tests COMMAND nexora_transport_tests)

    add_executable(nexora_tcp_transport_tests tests/tcp_transport_tests.cpp)
    target_link_libraries(nexora_tcp_transport_tests PRIVATE Nexora::Core)
    target_compile_features(nexora_tcp_transport_tests PRIVATE cxx_std_20)
    add_test(NAME nexora_tcp_transport_tests COMMAND nexora_tcp_transport_tests)

    add_executable(nexora_identity_tests tests/identity_tests.cpp)
    target_link_libraries(nexora_identity_tests PRIVATE Nexora::Core)
    target_compile_features(nexora_identity_tests PRIVATE cxx_std_20)
    add_test(NAME nexora_identity_tests COMMAND nexora_identity_tests)
endif()
