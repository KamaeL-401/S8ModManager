#pragma once

#include <algorithm>
#include <array>
#include <cstdint>

namespace s8::pungun::cities {

// 18AC320은 도시 번호 한 바이트를 읽어 marks[id - 1]에 상태를 누적한다.
// 번호 0과 미사용 번호도 원작의 51칸 밖에 쓰지 않게 한 번의 수집 동안만 공간을 둔다.
struct TargetWork {
    static constexpr unsigned base = 51, limit = 67;
    std::array<std::int32_t, 256> by_id{};

    explicit TargetWork(const std::int32_t* source) {
        std::copy_n(source, base, by_id.data() + 1);
    }

    std::int32_t* marks() { return by_id.data() + 1; }

    void copy_back(std::int32_t* dest) const {
        std::copy_n(by_id.data() + 1, base, dest);
    }
};

struct TargetDisplay {
    using Extra = std::array<std::int32_t, TargetWork::limit - TargetWork::base>;

    struct Cached {
        const std::int32_t* owner{};
        Extra values{};
    };

    std::array<Cached, 2> commands{};
    Extra active{};
    std::uintptr_t world{};

    void select_world(std::uintptr_t current) {
        if (world != current) {
            commands = {};
            active = {};
            world = current;
        }
    }

    void collect(unsigned command, const TargetWork& work, const std::int32_t* owner) {
        Extra values{};
        std::copy_n(work.by_id.data() + TargetWork::base + 1, values.size(), values.begin());
        if (owner) {
            for (auto& entry : commands)
                if (entry.owner == owner) entry = {};
            commands[command] = {owner, values};
        } else {
            active = values;
        }
    }

    void restore(const std::int32_t* owner) {
        active = {};
        for (const auto& entry : commands)
            if (owner && entry.owner == owner) active = entry.values;
    }

    int read(unsigned id, unsigned last) const {
        if (!world || id <= TargetWork::base || id > last || id > TargetWork::limit) return 0;
        return active[id - TargetWork::base - 1];
    }
};
} // namespace s8::pungun::cities
