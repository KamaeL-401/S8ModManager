// Standalone fixture for the production table update, without game hooks.
#include "../../src/game/trait_runtime_native.cpp"

int main() {
    using namespace s8::game;
    TraitRuntimeNative state;
    TraitRuntimeNative::Records live{};
    auto catalog = own::make_shared<s8::domain::TraitRuntimeCatalog>();
    catalog->metadata[70].voice = 13;
    catalog->metadata[71].voice = 0;
    catalog->metadata[72].present = true;
    catalog->metadata[72].name = "Renamed";
    catalog->metadata[72].background_trait = 30;
    live[72][VOICE_OFFSET] = std::byte{99};
    state.catalog = catalog;
    state.table = reinterpret_cast<std::uintptr_t>(&live) - state.RECORD_SIZE;

    const auto table = state.table;
    state.trait_pointer_offset = 0;
    state.game_root = reinterpret_cast<std::uintptr_t>(&table);
    state.sentinel_index = 0;
    catalog->traits[0].trait.id = 1;
    if (!apply_records(state, live) || live[72][VOICE_OFFSET] != std::byte{99}) return 1;

    // Effects in the sentinel stay unchanged while another writer resets two voices.
    live[70][VOICE_OFFSET] = std::byte{0};
    live[71][VOICE_OFFSET] = std::byte{99};
    live[72][VOICE_OFFSET] = std::byte{3};
    live[70][METADATA_OFFSET] = std::byte{2};

    auto expected = live;
    expected[70][VOICE_OFFSET] = std::byte{13};
    expected[71][VOICE_OFFSET] = std::byte{0};
    if (!prepare_records(state, state.game_root, 0, 500, false) || live != expected) return 2;

    // A save arriving before the next poll must still reject unrelated edits.
    state.pending = true;
    if (prepare_records(state, state.game_root, 0, 1000, false) ||
        state.status != TraitRuntimeStatus::Conflict) return 3;

    live = state.replacement;
    live[70][VOICE_OFFSET] = std::byte{0};
    catalog->metadata[70].voice = 7;
    if (!prepare_records(state, state.game_root, 0, 1500, false) ||
        live[70][VOICE_OFFSET] != std::byte{7}) return 4;

    return 0;
}
