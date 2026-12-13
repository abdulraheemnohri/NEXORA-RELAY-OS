#include "nexora/identity.hpp"

#include <cstdlib>
#include <iostream>
#include <vector>

namespace {
int failures = 0;
void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

void test_identity_sign_and_verify() {
    nexora::DeviceIdentity identity;
    check(identity.generate().ok(), "generate Ed25519 identity");
    check(identity.initialized(), "identity initialized");
    check(identity.public_key() != nexora::IdentityPublicKey{}, "public key is non-zero");

    const std::vector<std::byte> message{
        std::byte{0x4e}, std::byte{0x58}, std::byte{0x52}, std::byte{0x4c},
        std::byte{0x01}, std::byte{0x02}
    };
    nexora::IdentitySignature signature{};
    check(identity.sign(message, signature).ok(), "sign identity challenge");
    check(nexora::DeviceIdentity::verify(identity.public_key(), message, signature),
          "verify valid identity signature");

    auto altered = message;
    altered[0] = std::byte{0x00};
    check(!nexora::DeviceIdentity::verify(identity.public_key(), altered, signature),
          "reject signature over altered message");

    auto wrong_signature = signature;
    wrong_signature[0] ^= std::byte{0x01};
    check(!nexora::DeviceIdentity::verify(identity.public_key(), message, wrong_signature),
          "reject altered signature");
}

void test_fingerprint_and_key_separation() {
    nexora::DeviceIdentity first;
    nexora::DeviceIdentity second;
    check(first.generate().ok() && second.generate().ok(), "generate two identities");
    const auto first_fingerprint = first.fingerprint();
    check(!first_fingerprint.empty(), "fingerprint is available");
    check(first_fingerprint == first.fingerprint(), "fingerprint is stable");
    check(first_fingerprint != second.fingerprint(), "different keys have different fingerprints");
    check(first_fingerprint.size() == 71, "fingerprint uses grouped 256-bit hex format");
}
}

int main() {
    test_identity_sign_and_verify();
    test_fingerprint_and_key_separation();
    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "All NEXORA identity tests passed\n";
    return EXIT_SUCCESS;
}
