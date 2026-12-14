#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace s8::platform::windows {

bool read_memory(std::uintptr_t address, std::span<std::byte> bytes);
bool write_memory(std::uintptr_t address, std::span<const std::byte> bytes);
bool write_data_memory(std::uintptr_t address, std::span<const std::byte> bytes);
bool write_code_memory(std::uintptr_t address, std::span<const std::byte> bytes);
bool write_specialty_slot(std::uintptr_t slot, std::uintptr_t object);
bool is_committed_memory(std::uintptr_t address, std::size_t size);

// 자기 프로세스 메모리를 ReadProcessMemory(GetCurrentProcess(), ...) 와 같은 꼴로 읽는다.
// 시스템 호출 대신 예외 처리로 읽어서, 자주 불러도 커널에 들어가지 않는다(12-14 ETW 측정 근거).
inline bool read_self(const void* address, void* output, std::size_t size, std::size_t* copied = nullptr) {
    const bool read = address && read_memory(reinterpret_cast<std::uintptr_t>(address),
        std::span(static_cast<std::byte*>(output), size));
    if (copied)
        *copied = read ? size : 0;
    return read;
}

} // namespace s8::platform::windows
