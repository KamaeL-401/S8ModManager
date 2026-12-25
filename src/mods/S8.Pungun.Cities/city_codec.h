#pragma once

#include <Windows.h>
#include <compressapi.h>
#include <cstdint>
#include <cstring>
#include <istream>
#include <string>
#include <string_view>

#pragma comment(lib, "cabinet.lib")

namespace s8::pungun::cities::codec {
// S8CITY02 | 원본 크기 | Adler-32 | 기존 S8CITY01 파일 전체를 LZMS로 압축한 내용
constexpr std::string_view packed_magic = "S8CITY02";
constexpr std::size_t header_size = 16;
constexpr std::size_t limit = 64 * 1024 * 1024;

inline std::uint32_t checksum(std::string_view bytes) {
    std::uint32_t a = 1, b = 0;
    for (unsigned char byte : bytes) {
        a = (a + byte) % 65521;
        b = (b + a) % 65521;
    }

    return (b << 16) | a;
}

// 압축 실패 또는 용량 증가 시 기존 형식 그대로 저장한다.
inline std::string pack(std::string raw) {
    COMPRESSOR_HANDLE handle{};
    if (raw.size() <= header_size || raw.size() > limit ||
        !CreateCompressor(COMPRESS_ALGORITHM_LZMS, nullptr, &handle))
        return raw;

    std::string packed(raw.size(), '\0');
    std::size_t written{};
    const bool ok = Compress(handle, raw.data(), raw.size(), packed.data() + header_size,
                             packed.size() - header_size, &written);
    CloseCompressor(handle);
    if (!ok || written + header_size >= raw.size())
        return raw;

    const auto size = static_cast<std::uint32_t>(raw.size());
    const auto sum = checksum(raw);
    std::memcpy(packed.data(), packed_magic.data(), packed_magic.size());
    std::memcpy(packed.data() + 8, &size, 4);
    std::memcpy(packed.data() + 12, &sum, 4);
    packed.resize(header_size + written);

    return packed;
}

inline std::string read(std::istream& input) {
    input.seekg(0, std::ios::end);
    const std::streamoff length = input.tellg();
    if (length < 16 || length > static_cast<std::streamoff>(limit))
        return {};

    input.seekg(0);
    std::string bytes(static_cast<std::size_t>(length), '\0');
    if (!input.read(bytes.data(), length))
        return {};
    if (!bytes.starts_with(packed_magic))
        return bytes;

    std::uint32_t size{}, sum{};
    std::memcpy(&size, bytes.data() + 8, 4);
    std::memcpy(&sum, bytes.data() + 12, 4);
    if (size <= bytes.size() || size > limit)
        return {};

    std::string raw(size, '\0');
    DECOMPRESSOR_HANDLE handle{};
    if (!CreateDecompressor(COMPRESS_ALGORITHM_LZMS, nullptr, &handle))
        return {};

    std::size_t written{};
    const bool ok = Decompress(handle, bytes.data() + header_size, bytes.size() - header_size,
                               raw.data(), raw.size(), &written);
    CloseDecompressor(handle);
    if (!ok || written != size || checksum(raw) != sum)
        return {};

    return raw;
}
} // namespace s8::pungun::cities::codec
