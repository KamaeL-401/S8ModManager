#include "ai_war_policy.h"
#include "../platform/windows/code_memory.h"
#include "../platform/windows/process_memory.h"

#include <algorithm>

namespace s8::game {
bool reset_ai_war_history(AiWarPolicy& state) {
    if (!state.cave)
        return true;
    // 1000..2FFF는 판단 통계와 세력별 권고 기록이다. 3000부터의 수락 판정 코드는 건드리지 않는다.
    const std::array<std::byte, 0x2000> empty{};
    return platform::windows::write_code_memory(state.cave + 0x1000, empty);
}

namespace {

// Provenance: WOOSEOK99/S8RPKCheats@068ca1d881edf870f7cf06f935cf50e286004af8,
// War/Roadblock.cpp, AIRefusalWarFix.cpp, AIHighHonorSurrenderFix.cpp.
constexpr std::array ATTACK_ORIGINAL = native_hex("493B4D30740A488B4718493B45387522");

constexpr std::array POST_ORIGINAL = native_hex("483BC30F8538FDFFFF");
constexpr std::array SURRENDER_ORIGINAL = native_hex("48897DC048895DC8488975E8488B4620");
constexpr std::array ATTACK_TEMPLATE =
    native_hex("49bb1111111111111111f049ff034885c90f846c010000498b55104885d20f845f0100004839d10f84470100004883ec"
    "2048b82222222222222222ffd04883c42084c00f852b010000488b8790000000488b4010493b45307419488b4718493b"
    "4538740f49bb1111111111111111f049ff43084889fa4889f14883ec2048b83333333333333333ffd04883c4204d8b45"
    "104c8b8f900000004d8b491049ba1111111111111111410fb640083d960000000f8784000000c1e0054d8d9402000100"
    "004d390275744d394a08756e48b85555555555555555488b0049394210755b488b88e00000004885c974064c39411874"
    "490fb790d07200006bd20c0fb680d272000001c2413b52187230413b521c732ab8cdcc8c3f660f6ec80f2fc1721cb800"
    "00a03f660f6ec8f30f59c149bb1111111111111111f049ff4350488b8790000000488b4010493b4530750db8cdcc8c3f"
    "660f6ec8f30f59c10f2fc676260f28f04989ff49bb1111111111111111f049ff4310eb0f49bb1111111111111111f049"
    "ff431848b84444444444444444ffe0");
// 권고 뒤 도시 소유 세력(rax)이 권고 세력(rbx)과 달라야 실패다.
// 32바이트 기록은 권고 세력, 상대, 세계, 시작 월, 종료 월(미포함) 순이다.
// 아래의 짧은 분기는 모두 원래 비교 명령으로 돌아간다.
constexpr auto POST_TEMPLATE = native_hex(
    "483bc374004885c074004885db7400"
    "49bb55555555555555554d8b1b4d85db7400"
    "440fb643084181f8960000007700"
    "49ba111111111111111141c1e0054d01c2"
    "410fb793d07200006bd20c410fb68bd272000001ca"
    "49895a00498942084d895a104189521883c2024189521c");
constexpr std::array SURRENDER_TEMPLATE =
    native_hex("80f9010f852f0100004881ecd0000000488944242048894c242848895424304c894424384c894c24404c895424484c89"
    "5c2450f30f7f442460f30f7f4c2470f30f7f942480000000f30f7f9c2490000000f30f7fa424a0000000f30f7fac24b0"
    "0000004885f67476488b4e204885c9746d48b81111111111111111ffd04885c0745c488b80c00000004885c074500fb6"
    "405e83e00f83f80b724483e80b488d15b20000000fb60402898424c0000000b96400000031d24531c048b82222222222"
    "222222ffd03b8424c00000007210c644242802c64424301966c745a00219488b442420488b4c2428488b5424304c8b44"
    "24384c8b4c24404c8b5424484c8b5c2450f30f6f442460f30f6f4c2470f30f6f942480000000f30f6f9c2490000000f3"
    "0f6fa424a0000000f30f6fac24b00000004881c4d000000048897dc048895dc8488975e8488b4620ff25000000003333"
    "3333333333331e140a0501");

static_assert(ATTACK_TEMPLATE.size() == 399);
static_assert(SURRENDER_TEMPLATE.size() == 0x15b);

struct Marker {
    std::uint64_t value = 0;
    std::uintptr_t replacement = 0;
};

bool relocate(std::span<std::byte> code, std::span<const Marker> markers) {
    bool valid = true;

    for (const Marker& marker : markers) {
        valid = (replace_native_marker(code, marker.value, marker.replacement) != 0) && valid;
    }

    return valid;
}

constexpr std::array BRANCH_ORIGINAL = native_hex("751E");
constexpr std::array BRANCH_REPLACEMENT = native_hex("9090");
constexpr std::array SELECT_ORIGINAL = native_hex("0F45FD");
constexpr std::array SELECT_REPLACEMENT = native_hex("909090");
constexpr std::array ATTACK_BRANCH_ORIGINAL = native_hex("740D");
constexpr std::array ATTACK_BRANCH_REPLACEMENT = native_hex("EB0D");
constexpr std::array RESULT_ORIGINAL = native_hex("B801000000");
constexpr std::array RESULT_REPLACEMENT = native_hex("B800000000");

// The cave holds every template; a group is linked to it only when its own
// sites still hold the game's bytes, so one item can run while another mod
// owns the other item's sites.
bool prepare_cave(AiWarPolicy& state, std::uintptr_t base) {
    const std::uintptr_t cave = platform::windows::allocate_code_near(base + 0x0144d248, 0x4000);

    if (!cave) {
        return false;
    }

    std::array<std::byte, 0x4000> code{};

    std::copy(ATTACK_TEMPLATE.begin(), ATTACK_TEMPLATE.end(), code.begin());
    std::copy(POST_TEMPLATE.begin(), POST_TEMPLATE.end(), code.begin() + 0x600);
    std::copy(SURRENDER_TEMPLATE.begin(), SURRENDER_TEMPLATE.end(), code.begin() + 0x3000);

    const std::array<Marker, 5> attack_markers{{
        {0x1111111111111111ULL, cave + 0x1000}, {0x2222222222222222ULL, base + 0x017af090},
        {0x3333333333333333ULL, base + 0x017a5130}, {0x4444444444444444ULL, base + 0x0144d27a},
        {0x5555555555555555ULL, base + 0x02e98bc8}
    }};

    const std::array<Marker, 2> post_markers{{
        {0x1111111111111111ULL, cave + 0x1100}, {0x5555555555555555ULL, base + 0x02e98bc8}
    }};

    const std::array<Marker, 3> surrender_markers{{
        {0x1111111111111111ULL, base + 0x017121d0}, {0x2222222222222222ULL, base + 0x00125aa0},
        {0x3333333333333333ULL, base + 0x0193ca40}
    }};

    bool valid = relocate(std::span<std::byte>(code).subspan(0, ATTACK_TEMPLATE.size()), attack_markers);

    valid = relocate(std::span<std::byte>(code).subspan(0x600, POST_TEMPLATE.size()), post_markers) && valid;
    valid = relocate(std::span<std::byte>(code).subspan(0x3000, SURRENDER_TEMPLATE.size()), surrender_markers) && valid;
    constexpr auto resume = 0x600 + POST_TEMPLATE.size();
    for (const auto displacement : {4u, 9u, 14u, 32u, 46u})
        code[0x600 + displacement] = static_cast<std::byte>(POST_TEMPLATE.size() - displacement - 1);

    std::copy(POST_ORIGINAL.begin(), POST_ORIGINAL.end(), code.begin() + resume);
    valid = put_native_rel32(code, resume + 5, cave + resume + 5, base + 0x1451c26) && valid;
    code[resume + 9] = std::byte{0xe9};
    valid = put_native_rel32(code, resume + 10, cave + resume + 10, base + 0x1451eee) && valid;

    if (!valid || !platform::windows::write_code_memory(cave, code)) {
        platform::windows::free_code(cave);
        return false;
    }

    state.module_base = base;
    state.cave = cave;
    return true;
}

bool link_decisions(AiWarPolicy& state) {
    const std::uintptr_t base = state.module_base;

    if (!native_bytes_match(base + 0x01464b91, BRANCH_ORIGINAL) ||
        !native_bytes_match(base + 0x01464b83, SELECT_ORIGINAL) ||
        !native_bytes_match(base + 0x0145aee6, ATTACK_BRANCH_ORIGINAL) ||
        !native_bytes_match(base + 0x0145bdab, RESULT_ORIGINAL) ||
        !native_bytes_match(base + 0x0144d248, ATTACK_ORIGINAL) ||
        !native_bytes_match(base + 0x01451ee5, POST_ORIGINAL)) {
        state.decisions.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
        return false;
    }

    NativePatchGroup patches{};
    bool valid = append_native_patch(patches, base + 0x01464b91, BRANCH_ORIGINAL, BRANCH_REPLACEMENT);

    valid = append_native_patch(patches, base + 0x01464b83, SELECT_ORIGINAL, SELECT_REPLACEMENT) && valid;
    valid = append_native_patch(patches, base + 0x0145aee6, ATTACK_BRANCH_ORIGINAL, ATTACK_BRANCH_REPLACEMENT) && valid;
    valid = append_native_patch(patches, base + 0x0145bdab, RESULT_ORIGINAL, RESULT_REPLACEMENT) && valid;
    valid = append_native_absolute_branch(patches, base + 0x0144d248, state.cave, ATTACK_ORIGINAL) && valid;
    valid = append_native_branch(patches, base + 0x01451ee5, state.cave + 0x600, POST_ORIGINAL) && valid;

    if (!valid) {
        state.decisions.last_result = platform::windows::CodePatchResult::WriteFailed;
        return false;
    }

    state.decisions = patches;
    state.decisions_linked = true;
    return true;
}

bool link_surrender(AiWarPolicy& state) {
    const std::uintptr_t base = state.module_base;

    if (!native_bytes_match(base + 0x0193ca30, SURRENDER_ORIGINAL)) {
        state.surrender.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
        return false;
    }

    NativePatchGroup patches{};

    if (!append_native_absolute_branch(patches, base + 0x0193ca30, state.cave + 0x3000, SURRENDER_ORIGINAL)) {
        state.surrender.last_result = platform::windows::CodePatchResult::WriteFailed;
        return false;
    }

    state.surrender = patches;
    state.surrender_linked = true;
    return true;
}

constexpr std::array RULERS_ORIGINAL = native_hex("0FB7D181FA9D030000");
constexpr std::array RULERS_PATCH = native_hex("31C0C3909090909090"); // xor eax, eax; ret
constexpr std::array RIVALRY_ORIGINAL = native_hex("0F8504010000");
constexpr std::array RIVALRY_PATCH = native_hex("909090909090");
constexpr std::array GOVERNOR_ORIGINAL = native_hex("0F84AE050000");
constexpr std::array GOVERNOR_PATCH = native_hex("909090909090");

bool link_bytes(NativePatchGroup& group, bool& linked, std::uintptr_t address,
    std::span<const std::byte> original, std::span<const std::byte> replacement) {
    if (!native_bytes_match(address, original)) {
        group.last_result = platform::windows::CodePatchResult::ExpectedBytesMismatch;
        return false;
    }

    NativePatchGroup patches{};

    if (!append_native_patch(patches, address, original, replacement)) {
        group.last_result = platform::windows::CodePatchResult::WriteFailed;
        return false;
    }

    group = patches;
    linked = true;
    return true;
}

} // namespace

bool set_ai_war_policy(AiWarPolicy& state, std::uintptr_t module_base, AiWarItem item, bool enabled) {
    if (item == AiWarItem::PeacefulRulers || item == AiWarItem::RivalryCheck || item == AiWarItem::GovernorCarries) {
        const bool rulers = item == AiWarItem::PeacefulRulers;
        const bool governor = item == AiWarItem::GovernorCarries;
        NativePatchGroup& bytes = rulers ? state.rulers : governor ? state.governor : state.rivalry;
        bool& bytes_linked = rulers ? state.rulers_linked : governor ? state.governor_linked : state.rivalry_linked;

        if (!module_base) {
            bytes.last_result = platform::windows::CodePatchResult::InvalidInput;
            return false;
        }

        if (!bytes_linked) {
            if (!enabled) {
                return true;
            }

            if (!(rulers     ? link_bytes(bytes, bytes_linked, module_base + 0x0145bd60, RULERS_ORIGINAL, RULERS_PATCH)
                  : governor ? link_bytes(bytes, bytes_linked, module_base + 0x01458434, GOVERNOR_ORIGINAL,
                      GOVERNOR_PATCH)
                             : link_bytes(bytes, bytes_linked, module_base + 0x0145b161, RIVALRY_ORIGINAL,
                                 RIVALRY_PATCH))) {
                return false;
            }
        }

        if (bytes.applied == enabled && !bytes.uncertain) {
            return true; // asked again for the state it is in
        }

        return set_native_patch_group(bytes, enabled);
    }

    const bool decisions = item == AiWarItem::Decisions;
    NativePatchGroup& group = decisions ? state.decisions : state.surrender;
    bool& linked = decisions ? state.decisions_linked : state.surrender_linked;

    if (!module_base || (state.module_base && state.module_base != module_base) ||
        (!decisions && item != AiWarItem::HonorSurrender)) {
        group.last_result = platform::windows::CodePatchResult::InvalidInput;
        return false;
    }

    if (!linked) {
        if (!enabled) {
            return true; // never applied: nothing to take back
        }

        if (!state.cave && !prepare_cave(state, module_base)) {
            group.last_result = platform::windows::CodePatchResult::WriteFailed;
            return false;
        }

        if (!(decisions ? link_decisions(state) : link_surrender(state))) {
            return false;
        }
    }

    if (group.applied == enabled && !group.uncertain) {
        return true;
    }

    return set_native_patch_group(group, enabled);
}

} // namespace s8::game
