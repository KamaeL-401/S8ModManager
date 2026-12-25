#include "updater.h"

#include "release_key.h"

#include <windows.h>
#include <bcrypt.h>

#include <array>
#include <fstream>

namespace s8::updater {
namespace {

struct Algorithm {
    BCRYPT_ALG_HANDLE handle = nullptr;

    explicit Algorithm(const wchar_t *name) {
        if (BCryptOpenAlgorithmProvider(&handle, name, nullptr, 0) < 0)
            handle = nullptr;
    }

    ~Algorithm() {
        if (handle)
            BCryptCloseAlgorithmProvider(handle, 0);
    }

    Algorithm(const Algorithm &) = delete;
    Algorithm &operator=(const Algorithm &) = delete;
};

struct HashState {
    BCRYPT_HASH_HANDLE handle = nullptr;

    explicit HashState(BCRYPT_ALG_HANDLE algorithm) {
        if (!algorithm || BCryptCreateHash(algorithm, &handle, nullptr, 0, nullptr, 0, 0) < 0)
            handle = nullptr;
    }

    ~HashState() {
        if (handle)
            BCryptDestroyHash(handle);
    }

    HashState(const HashState &) = delete;
    HashState &operator=(const HashState &) = delete;
};

std::string to_hex(std::span<const std::uint8_t> bytes) {
    constexpr char digits[] = "0123456789abcdef";
    std::string text;

    for (const auto byte : bytes) {
        text += digits[byte >> 4];
        text += digits[byte & 15];
    }

    return text;
}

} // namespace

std::string sha256_text(std::string_view text) {
    Algorithm sha(BCRYPT_SHA256_ALGORITHM);
    HashState hash(sha.handle);
    std::array<std::uint8_t, 32> digest{};
    if (!hash.handle ||
        BCryptHashData(hash.handle, reinterpret_cast<PUCHAR>(const_cast<char *>(text.data())),
            static_cast<ULONG>(text.size()), 0) < 0 ||
        BCryptFinishHash(hash.handle, digest.data(), static_cast<ULONG>(digest.size()), 0) < 0)
        return {};

    return to_hex(digest);
}

bool verify_signature(std::span<const std::uint8_t> data, std::span<const std::uint8_t> signature) {
    if (signature.size() != 64)
        return false;

    Algorithm sha(BCRYPT_SHA256_ALGORITHM);
    HashState hash(sha.handle);
    std::array<std::uint8_t, 32> digest{};
    if (!hash.handle ||
        BCryptHashData(hash.handle, const_cast<PUCHAR>(data.data()), static_cast<ULONG>(data.size()), 0) < 0 ||
        BCryptFinishHash(hash.handle, digest.data(), static_cast<ULONG>(digest.size()), 0) < 0)
        return false;

    // BCRYPT_ECCPUBLIC_BLOB: header, then X and Y.
    std::array<std::uint8_t, sizeof(BCRYPT_ECCKEY_BLOB) + 64> blob{};
    auto *header = reinterpret_cast<BCRYPT_ECCKEY_BLOB *>(blob.data());
    header->dwMagic = BCRYPT_ECDSA_PUBLIC_P256_MAGIC;
    header->cbKey = 32;

    std::copy(release_public_key.begin(), release_public_key.end(), blob.begin() + sizeof(BCRYPT_ECCKEY_BLOB));

    Algorithm ecdsa(BCRYPT_ECDSA_P256_ALGORITHM);
    BCRYPT_KEY_HANDLE key = nullptr;
    if (!ecdsa.handle || BCryptImportKeyPair(ecdsa.handle, nullptr, BCRYPT_ECCPUBLIC_BLOB, &key, blob.data(),
                                             static_cast<ULONG>(blob.size()), 0) < 0)
        return false;

    const bool valid = BCryptVerifySignature(key, nullptr, digest.data(), static_cast<ULONG>(digest.size()),
                                             const_cast<PUCHAR>(signature.data()),
                                             static_cast<ULONG>(signature.size()), 0) >= 0;
    BCryptDestroyKey(key);
    return valid;
}

std::expected<std::string, std::wstring> sha256_file(const std::filesystem::path &file) {
    std::ifstream in(file, std::ios::binary);
    if (!in)
        return std::unexpected(L"파일을 열 수 없습니다: " + file.wstring());

    Algorithm sha(BCRYPT_SHA256_ALGORITHM);
    HashState hash(sha.handle);
    if (!hash.handle)
        return std::unexpected(std::wstring(L"해시를 준비하지 못했습니다."));

    std::vector<char> buffer(1 << 20);
    while (in) {
        in.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const auto read = static_cast<ULONG>(in.gcount());
        if (read && BCryptHashData(hash.handle, reinterpret_cast<PUCHAR>(buffer.data()), read, 0) < 0)
            return std::unexpected(std::wstring(L"해시 계산에 실패했습니다."));
    }

    std::array<std::uint8_t, 32> digest{};
    if (BCryptFinishHash(hash.handle, digest.data(), static_cast<ULONG>(digest.size()), 0) < 0)
        return std::unexpected(std::wstring(L"해시 계산에 실패했습니다."));

    return to_hex(digest);
}

} // namespace s8::updater
