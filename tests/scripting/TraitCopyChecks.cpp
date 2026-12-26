// 독립 시험. 개발자 명령창에서 저장소 루트를 기준으로 실행한다.
// set obj=out\obj\S8.Scripting.Native\x64\Release
// cl /std:c++latest /EHsc /utf-8 /O2 /MD /Foout\ /Feout\TraitCopyChecks.exe tests\scripting\TraitCopyChecks.cpp %obj%\process_memory.obj %obj%\native_patch.obj %obj%\code_memory.obj %obj%\code_patch.obj %obj%\hook.obj out\x64\Release\S8.MinHook.lib /link /OPT:REF
#include "../../src/game/trait_runtime_native.cpp"
#include <cassert>

int main() {
    using namespace s8::game;
    NativeTraitTexts texts{};
    std::array<TraitRecord, 255> rows{};
    std::array<TraitRecord*, 255> table{};
    for (std::uint16_t id = 1; id < table.size(); ++id) {
        table[id] = &rows[id];
        std::memcpy(rows[id].bytes.data() + TRAIT_ID_OFFSET, &id, sizeof(id));
    }
    struct {
        std::byte padding[0x88];
        TraitRecord* traits[3];
    } officer{};
    published_pointer_offset = 0;
    published_root = reinterpret_cast<std::uintptr_t>(table.data());
    constexpr std::uintptr_t module = 0x140000000;
    published_module = module;
    published_texts = &texts;
    callback_gate = 0;
    const auto put = [&](int id, int slot, std::uint16_t type) {
        auto* dest = rows[id].bytes.data() + EFFECT_OFFSET + slot * sizeof(s8::domain::TraitEffect);
        std::memcpy(dest, &type, sizeof(type));
    };
    struct Case {
        std::uint16_t id;
        std::uint16_t effects[3];
    };
    constexpr Case cases[]{
        {1,{118}}, {10,{102}}, {11,{103,104}}, {17,{105,106}}, {19,{119}},
        {26,{107,108}}, {28,{117}}, {29,{122,112}}, {30,{113,114,115}},
        {55,{165}}, {59,{169}}, {61,{149}}, {68,{171}}, {69,{150,151}},
        {70,{172}}, {202,{145}}
    };
    officer.traits[2] = table[254];
    for (const auto& test : cases) {
        for (int i = 0; i < 3; ++i) {
            put(test.id, i, test.effects[i]);
            put(254, 5-i, test.effects[i]);
        }
        assert(effect_query(&officer, test.id) && match_cache.matched == 254);
        if (test.id == 11) {
            assert(officer_query(&officer, 11) && match_cache.matched == 254);
        }
        for (const auto& other : cases) {
            if (other.id != test.id) assert(!effect_query(&officer, other.id));
        }
        for (int i = 0; i < 3 && test.effects[i]; ++i) {
            put(254, 5-i, 0);
            assert(!effect_query(&officer, test.id));
            put(254, 5-i, test.effects[i]);
        }
    }
    // 원본 편집으로 추가된 공통 효과, 원본과 다른 복제 정보, 다른 칸과의 조합.
    put(254, 5, 185);
    put(10, 1, 185);
    assert(!effect_query(&officer, 10));
    put(71, 2, 102);
    officer.traits[1] = table[71];
    texts.entries[70].present = true;
    texts.entries[70].clone_source = 25;
    assert(effect_query(&officer, 10) && match_cache.matched == 71);
    assert(consume_match(10, module + 0x1902ef5, MESSAGE_SITES) == 0);
    match_cache.query_return = 0x1902e70;
    assert(consume_match(10, module + 0x1902ef5, MESSAGE_SITES) == 71);
    assert(consume_match(10, module + 0x1902ef5, MESSAGE_SITES) == 0);
    put(71, 2, 107);
    put(254, 5, 108);
    assert(effect_query(&officer, 26)); // 기존 명시적 복제
    texts.entries[70].clone_source = -1;
    assert(!effect_query(&officer, 26));
    assert(!effect_query(&officer, 10));
    std::puts("PASS: 16 copied abilities, missing effects, independent slots, legacy clone, message");
}
