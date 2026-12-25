#pragma once

#include <algorithm>
#include <iterator>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <numeric>

namespace s8::pungun::cities::transport {

// 통합치트 1.17의 도시별 금 수송 기록. 기본 도시의 기록은 원본만 관리한다.
using Address = std::uintptr_t;
using Word = std::uint32_t;

struct Record {
    Word marker, month;
    Address city, world, force;
    Word generation;
    std::byte bookkeeping[0x58 - 0x24];
    Word count, listed, flags, top_sum, total, available, reserve, status;
    Word padding78[2], ready, other, away, busy;
    Word padding90[4], history[3], amount, target, reason, paddingB8, fallback;
    Word top[10];
    std::uint64_t fingerprint;
    Word computed_month, revision, valid, complete;
    Word officers[64][12];
    std::byte tail[0x300];
};

static_assert(sizeof(Record) == 0x1000 && offsetof(Record, status) == 0x74
    && offsetof(Record, history) == 0xA0 && offsetof(Record, fingerprint) == 0xE8
    && offsetof(Record, officers) == 0x100);

template<class T>
T read(Address base, Address offset) {
    T value;
    std::memcpy(&value, reinterpret_cast<const void*>(base + offset), sizeof(value));
    return value;
}

// 기본 도시 집계는 51번에서 끝난다. 같은 순서로 해당 도시의 장수만 집계한다.
// 월과 소속 장수 상태가 그대로면 수송 처리에서 추가로 적어 둔 값을 유지한다.
inline void collect(Record& row, Address game, std::uint64_t fingerprint) {
    if (row.valid == 1 && row.computed_month == row.month && row.fingerprint == fingerprint)
        return;

    Record next{};
    std::copy_n(row.history, 3, next.history);
    next.revision = row.revision + 1;
    const auto player = read<Address>(row.world, 0xE0);

    for (unsigned i = 0; i <= 5200; ++i) {
        const auto person = read<Address>(row.world, 0x21BDF0 + i * sizeof(Address));
        if (!person || read<Address>(person, 0x18) != row.force || read<Address>(person, 0x20) != row.city)
            continue;

        const auto role = read<Address>(person, 0x10);
        if (read<Address>(person, 0) != game + 0x2688548 || !role) {
            next.flags |= 2;
            continue;
        }

        const auto rank = read<std::uint8_t>(role, 8);
        if (rank < 1 || rank > 7)
            continue;

        const auto info = read<Address>(person, 0xF0);
        const Word standard = info ? read<std::uint16_t>(info, 0x10) : 0;
        const Word raw = read<Word>(person, 0x374);
        const Word value = raw > 200000 ? standard : raw;
        Word candidate = value;
        for (auto& slot : next.top)
            if (candidate > slot)
                std::swap(candidate, slot);
        next.total += standard;
        next.fallback += raw > 200000;

        const auto busy = read<std::uint8_t>(person, 0x319);
        const auto away = read<std::uint8_t>(person, 0x370);
        if (rank <= 4 && !busy && !away) {
            next.available += raw == 0 ? standard : value;
            ++next.ready;
        }

        next.other += rank >= 4 && !away && person != player;
        next.away += away != 0;
        next.busy += busy != 0;
        if (++next.count > 64) {
            next.flags |= 1;
            continue;
        }

        const Word details[]{read<std::uint16_t>(person, 8), rank, raw, value, standard, busy, away,
            read<std::uint8_t>(person, 0x320), read<Word>(person, 0x368),
            read<std::uint16_t>(person, 0x28), read<std::uint16_t>(person, 0x2A), 0};

        std::memcpy(next.officers[next.listed++], details, sizeof(details));
    }

    next.top_sum = std::accumulate(std::begin(next.top), std::end(next.top), Word{});
    next.status = !next.count && !next.flags;
    next.fingerprint = fingerprint;
    next.computed_month = row.month;
    next.valid = next.complete = 1;

    constexpr auto start = offsetof(Record, count);
    std::memcpy(reinterpret_cast<std::byte*>(&row) + start,
        reinterpret_cast<const std::byte*>(&next) + start, sizeof(Record) - start);
}

} // namespace s8::pungun::cities::transport
