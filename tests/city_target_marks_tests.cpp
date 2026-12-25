// Standalone MSVC test. Supply third_party/minhook/include, without linking MinHook.
#include "../src/mods/S8.Pungun.Cities/city_target_marks.cpp"
#include <cassert>
#include <cstdio>

using namespace s8::pungun::cities;

static int created, enabled, removed, fail_create, fail_enable;
MH_STATUS WINAPI MH_Initialize() { return MH_OK; }

MH_STATUS WINAPI MH_CreateHook(void*, void*, void**) {
    return ++created == fail_create ? MH_ERROR_UNSUPPORTED_FUNCTION : MH_OK;
}

MH_STATUS WINAPI MH_EnableHook(void*) {
    return ++enabled == fail_enable ? MH_ERROR_MEMORY_PROTECT : MH_OK;
}

MH_STATUS WINAPI MH_RemoveHook(void*) {
    ++removed;
    return MH_OK;
}

const char* WINAPI MH_StatusToString(MH_STATUS) { return "test"; }

static Ptr simulate(Ptr id, Ptr value, Ptr, Ptr, Ptr, Ptr, Marks marks, Ptr last) {
    assert(last == 987 && marks[50] == 9);
    marks[0] = 1;
    marks[50] = 2;
    marks[-1] = 4;
    marks[254] = 4;
    for (unsigned i = 51; i < 67; ++i) assert(marks[i] == 0);

    if (id) {
        marks[id - 1] = static_cast<int>(value);
        if (marks[id - 1] != 3) marks[id - 1] = 2;
    }

    return 123;
}

int main() {
    // Test installation rollback with a dummy image. No game process is needed.
    std::vector<unsigned char> image(CITY_WORLD_POINTER_RVA + 8);
    const auto put = [&](unsigned rva, std::initializer_list<unsigned char> bytes) {
        std::copy(bytes.begin(), bytes.end(), image.begin() + rva);
    };

    for (auto x : {0x18AD640, 0x18AD330}) put(x, {0x4C,0x89,0x4C,0x24,0x20});
    put(0x1B062E0, {0x0F,0x10,0x01,0x48,0x8B});
    put(0x1AFD840, {0x48,0x8B,0x15,0x81,0xB3});
    for (auto x : {0x1AFE620, 0x1AFE6B0}) put(x, {0x44,0x0F,0xB6,0x42,0x08});
    for (auto x : {0x1AFE670, 0x1AFE700}) put(x, {0x0F,0xB6,0x51,0x08,0x48});

    auto install = [&](unsigned n) {
        created = enabled = removed = 0;
        return install_target_marks(reinterpret_cast<Ptr>(image.data()), n, [](const auto&) {});
    };

    assert(install(0) && created == 0);
    assert(!install(17) && created == 0);

    for (int i = 1; i <= 8; ++i) {
        fail_create = i;
        assert(!install(1) && removed == i - 1 && enabled == 0);
        fail_create = 0;
        fail_enable = i;
        assert(!install(16) && removed == 8 && enabled == i);
        fail_enable = 0;
    }

    assert(install(1) && last_city == 52 && enabled == 8);
    assert(install(16) && last_city == 67 && enabled == 8);
    Ptr current = 1;
    world = &current;
    original_collect[0] = original_collect[1] = simulate;
    original_copy = [](Marks) { return 99; };
    original_read = [](unsigned) { return 42; };
    format_label = [](int value) -> Ptr { return 100 + value; };

    for (int i = 0; i < 2; ++i) {
        original_row[i] = [](Marks p, Ptr) {
            p[1] = 42;
            return p;
        };

        original_label[i] = [](Ptr) -> Ptr { return 42; };
    }

    int a[53]{}, b[53]{};
    a[0] = a[52] = 88;

    const auto run = [](int* storage, unsigned cmd, unsigned id, int value, bool cached) {
        storage[51] = 9;
        const Ptr list = cached ? reinterpret_cast<Ptr>(storage + 52) : 0;
        const auto fn = cmd ? collect<1> : collect<0>;
        assert(fn(id, value, 0, list, 0, 0, storage + 1, 987) == 123);
        assert(storage[1] == 1 && storage[51] == 2);
    };

    std::uint8_t city[9]{};
    const auto ptr = reinterpret_cast<Ptr>(city);
    int out[10]{};
    city[8] = 51;
    assert(row<0>(out, ptr)[1] == 42 && label<1>(ptr) == 42 && read_index(50) == 42);

    for (unsigned id = 52; id <= 67; ++id) {
        city[8] = static_cast<std::uint8_t>(id);
        run(a, 0, id, 3, true);
        assert(copy_cached(a + 1) == 99 && read_index(id - 1) == 3);
        assert(row<0>(out, ptr)[1] == 3 && label<0>(ptr) == 103);
        run(b, 1, id, 2, false);
        assert(row<1>(out, ptr)[1] == 2 && label<1>(ptr) == 102);
        run(b, 1, 0, 0, false);
        assert(read_index(id - 1) == 0);
        copy_cached(a + 1);
        assert(read_index(id - 1) == 3 && a[0] == 88 && a[52] == 88);
    }

    assert(read_index(67) == 0 && read_index(~0u) == 0);
    last_city = 52;
    assert(read_index(66) == 0);
    last_city = 67;
    run(b, 1, 52, 2, true);
    copy_cached(b + 1);
    assert(read_index(51) == 2 && read_index(66) == 0);
    copy_cached(a + 1);
    assert(read_index(66) == 3 && read_index(51) == 0);
    reset_target_marks();
    copy_cached(a + 1);
    assert(read_index(66) == 0);
    run(a, 0, 64, 3, false);
    ++current;
    assert(read_index(63) == 0);
    std::puts("PASS: target marks, cache, display, bounds, install rollback");
}
