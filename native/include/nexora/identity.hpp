#pragma once

#include "nexora/core.hpp"

#include <array>
#include <cstddef>
#include <span>
#include <string>

namespace nexora {

inline constexpr std::size_t kIdentityPublicKeyBytes = 32;
inline constexpr std::size_t kIdentitySignatureBytes = 64;
using IdentityPublicKey = std::array<std::byte, kIdentityPublicKeyBytes>;
using IdentitySignature = std::array<std::byte, kIdentitySignatureBytes>;

// Ed25519 identity key. The secret key is held only in this object and wiped
// on destruction. Persistence must be delegated to an OS-protected keystore.
class DeviceIdentity final {
public:
    DeviceIdentity() = default;
    ~DeviceIdentity();

    DeviceIdentity(const DeviceIdentity&) = delete;
    DeviceIdentity& operator=(const DeviceIdentity&) = delete;
    DeviceIdentity(DeviceIdentity&& other) noexcept;
    DeviceIdentity& operator=(DeviceIdentity&& other) noexcept;

    [[nodiscard]] Status generate();
    [[nodiscard]] bool initialized() const noexcept { return initialized_; }
    [[nodiscard]] const IdentityPublicKey& public_key() const noexcept { return public_key_; }
    [[nodiscard]] std::string fingerprint() const;

    [[nodiscard]] Status sign(std::span<const std::byte> message,
                              IdentitySignature& signature) const;

    [[nodiscard]] static bool verify(const IdentityPublicKey& public_key,
                                     std::span<const std::byte> message,
                                     const IdentitySignature& signature) noexcept;

private:
    void wipe() noexcept;

    IdentityPublicKey public_key_{};
    std::array<std::byte, 64> secret_key_{};
    bool initialized_{false};
};

} // namespace nexora
