#include "nexora/identity.hpp"

#include <sodium.h>

#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

namespace nexora {
namespace {
bool sodium_ready() noexcept {
    return sodium_init() >= 0;
}
} // namespace

DeviceIdentity::~DeviceIdentity() {
    wipe();
}

DeviceIdentity::DeviceIdentity(DeviceIdentity&& other) noexcept
    : public_key_(other.public_key_),
      secret_key_(other.secret_key_),
      initialized_(other.initialized_) {
    other.wipe();
}

DeviceIdentity& DeviceIdentity::operator=(DeviceIdentity&& other) noexcept {
    if (this != &other) {
        wipe();
        public_key_ = other.public_key_;
        secret_key_ = other.secret_key_;
        initialized_ = other.initialized_;
        other.wipe();
    }
    return *this;
}

void DeviceIdentity::wipe() noexcept {
    sodium_memzero(secret_key_.data(), secret_key_.size());
    sodium_memzero(public_key_.data(), public_key_.size());
    initialized_ = false;
}

Status DeviceIdentity::generate() {
    wipe();
    if (!sodium_ready()) {
        return Status::failure(ErrorCode::internal_error, "libsodium initialization failed");
    }

    static_assert(crypto_sign_PUBLICKEYBYTES == kIdentityPublicKeyBytes);
    static_assert(crypto_sign_SECRETKEYBYTES == 64);
    if (crypto_sign_keypair(
            reinterpret_cast<unsigned char*>(public_key_.data()),
            reinterpret_cast<unsigned char*>(secret_key_.data())) != 0) {
        wipe();
        return Status::failure(ErrorCode::internal_error, "Ed25519 key generation failed");
    }

    initialized_ = true;
    return Status::success();
}

std::string DeviceIdentity::fingerprint() const {
    if (!initialized_ || !sodium_ready()) {
        return {};
    }

    std::array<unsigned char, 32> digest{};
    if (crypto_generichash(digest.data(), digest.size(),
            reinterpret_cast<const unsigned char*>(public_key_.data()),
            public_key_.size(), nullptr, 0) != 0) {
        sodium_memzero(digest.data(), digest.size());
        return {};
    }

    std::ostringstream output;
    output << std::uppercase << std::hex << std::setfill('0');
    for (std::size_t i = 0; i < digest.size(); ++i) {
        if (i != 0 && (i % 4U) == 0U) {
            output << ':';
        }
        output << std::setw(2) << static_cast<unsigned int>(digest[i]);
    }
    sodium_memzero(digest.data(), digest.size());
    return output.str();
}

Status DeviceIdentity::sign(std::span<const std::byte> message,
                            IdentitySignature& signature) const {
    if (!initialized_) {
        return Status::failure(ErrorCode::invalid_argument, "Device identity is not initialized");
    }
    if (!sodium_ready()) {
        return Status::failure(ErrorCode::internal_error, "libsodium initialization failed");
    }
    if (message.size() > static_cast<std::size_t>(std::numeric_limits<unsigned long long>::max())) {
        return Status::failure(ErrorCode::invalid_argument, "Message is too large to sign");
    }

    unsigned long long signature_length = 0;
    const int result = crypto_sign_detached(
        reinterpret_cast<unsigned char*>(signature.data()), &signature_length,
        reinterpret_cast<const unsigned char*>(message.data()),
        static_cast<unsigned long long>(message.size()),
        reinterpret_cast<const unsigned char*>(secret_key_.data()));
    if (result != 0 || signature_length != kIdentitySignatureBytes) {
        sodium_memzero(signature.data(), signature.size());
        return Status::failure(ErrorCode::internal_error, "Ed25519 signing failed");
    }
    return Status::success();
}

bool DeviceIdentity::verify(const IdentityPublicKey& public_key,
                            std::span<const std::byte> message,
                            const IdentitySignature& signature) noexcept {
    if (!sodium_ready() ||
        message.size() > static_cast<std::size_t>(std::numeric_limits<unsigned long long>::max())) {
        return false;
    }
    return crypto_sign_verify_detached(
        reinterpret_cast<const unsigned char*>(signature.data()),
        reinterpret_cast<const unsigned char*>(message.data()),
        static_cast<unsigned long long>(message.size()),
        reinterpret_cast<const unsigned char*>(public_key.data())) == 0;
}

} // namespace nexora
