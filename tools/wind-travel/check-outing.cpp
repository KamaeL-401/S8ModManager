#define NOMINMAX
#include <Windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <atomic>
#include <chrono>
#include <cstdio>
#include "../../src/mods/S8.Pungun.Travel/travellers.h"
#include "../../src/scripting/map_controller.h"

namespace travel {
constexpr int luoyang = 18;
MapController prepare(const fs::path&, int, int, int, const std::array<bool,68>&,
    const std::vector<TravelOfficer>&, unsigned);
void farewell(bool);

extern std::atomic<int> talkTo;
int reached();

void log(const char* event, int hero, int from, int to) noexcept {
    std::printf("%s hero=%d from=%d to=%d\n", event, hero, from, to);
}
}

static void check(bool result, const char* failure) {
    if (!result) throw std::runtime_error(failure);
}

// Exercise the callbacks registered with the manager, using deployed travel assets.
// 재야 장수가 이웃 도시로 떠나고, 주인공이 불러 만나면 교류를 부탁한다.
static void check_travellers(const std::filesystem::path& root) {
    std::array<bool,68> cities;
    cities.fill(true);
    cities[0] = false;
    std::vector<travel::TravelOfficer> people;
    for (int i = 0; i < 64; ++i) people.push_back({100 + i, i + 1, i % 3 == 0});

    auto controller = travel::prepare(root, 49, 565, 18, cities, people, 7);
    float m[32]{};
    double slowest = 0;

    for (int i = 0; i < 600; ++i) {
        Sleep(5); // 길 찾기는 뒤에서 한다.
        const auto start = std::chrono::steady_clock::now();
        check(controller.frame(m, 1.f/60, 960, 540, 0, false) == 0, "travellers walk");
        slowest = std::max(slowest,
            std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    }

    int shown = 0, met = -1, x, y;
    for (int i = 0; i < 64; ++i) {
        check(controller.command(TravellerId, i) == 100 + i, "traveller id");
        if (controller.place(FirstTravellerPlace + i, &x, &y)) ++shown, met = i;
    }

    for (int zoom = 0; met < 0 && zoom < 12; ++zoom) {
        controller.frame(m, 1.f/60, 960, 540, -120, true);
        for (int i = 0; i < 64; ++i)
            if (controller.place(FirstTravellerPlace + i, &x, &y) && y > 60 && y < 1000 && x > 40 && x < 1880) met = i;
    }

    check(met >= 0, "someone is on the road near Jianning");
    controller.place(FirstTravellerPlace + met, &x, &y);
    check(controller.pick(x, y + 8), "select a traveller");
    const int id = controller.command(ChosenId, 0);
    check(id >= 100 && controller.answer(true), "ride to the traveller");
    for (int i = 0; i < 36000 && !travel::talkTo; ++i)
        check(controller.frame(m, 1.f/60, 960, 540, 0, false) == 0, "riding");
    check(travel::talkTo == id, "meet the chosen traveller");

    travel::farewell(true);
    check(!travel::talkTo && !controller.command(Walking, 0), "part");
    for (int i = 0; i < 64; ++i)
        check(controller.command(TravellerId, i) != id, "a recruited traveller leaves the road");
    std::printf("travellers: met %d, slowest frame %.1f ms\n", id, slowest);
}

static void check_outing(const std::filesystem::path& root) {
    using Microsoft::WRL::ComPtr;
    travel::Field field;
    std::ifstream roads(root / "roads.bin", std::ios::binary);
    field.load(roads);

    const auto start = field.xyz.at(field.gates.at(49));
    const auto target = field.xyz.at(field.gates.at(travel::luoyang));

    auto prepare = [&](int hero) {
        std::array<bool,68> cities;
        cities.fill(true);
        cities[0] = false;

        return travel::prepare(root, 49, hero, 18, cities, {}, 1);
    };

    ComPtr<ID3D11Device> device;
    HRESULT result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        nullptr, 0, D3D11_SDK_VERSION, &device, nullptr, nullptr);
    if (FAILED(result)) result = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0,
        nullptr, 0, D3D11_SDK_VERSION, &device, nullptr, nullptr);
    check(SUCCEEDED(result), "create D3D11 device");

    ComPtr<ID3D11DeviceContext> immediate;
    device->GetImmediateContext(&immediate);

    auto refs = [&] {
        immediate->AddRef();
        return immediate->Release();
    };

    const auto baseline = refs();
    {
        // A missing rider fails after the six per-traveller buffers are created.
        auto missing = prepare(-1);
        ComPtr<ID3D11DeviceContext> failed;
        check(SUCCEEDED(device->CreateDeferredContext(0, &failed)), "create failed recording context");
        check(!missing.record(failed.Get()), "missing model should fail");
    }

    check(refs() == baseline, "failed recording retained the immediate context");
    auto controller = prepare(565);
    ComPtr<ID3D11DeviceContext> context;
    check(SUCCEEDED(device->CreateDeferredContext(0, &context)), "create deferred context");
    check(controller.record(context.Get()), "record rider and horse with their materials");

    ComPtr<ID3D11CommandList> commands;
    check(SUCCEEDED(context->FinishCommandList(FALSE, &commands)), "finish actor draw commands");
    check(refs() > baseline, "active scene needs the immediate context");

    float m[32]{};
    auto actor = [&] { return travel::Point{m[24], m[25], m[26] - .015f}; };

    auto screen = [&](travel::Point p) {
        return std::pair{std::lround(960 * (1 + m[0]*p.x + m[1]*p.y + m[3])),
            std::lround(540 * (1 - m[4]*p.x - m[5]*p.y - m[6]*p.z - m[7]))};
    };

    check(controller.frame(m, 0, 960, 540, -2400, false) == 0, "open Jianning view");
    check(travel::distance(actor(), start) < .001f, "start at Jianning");

    // Pan solely via viewport edges, then click the projected Luoyang gate.
    for (int i = 0; i < 160; ++i) {
        auto [x,y] = screen(target);
        if (x >= 40 && x <= 1880 && y >= 40 && y <= 1040) break;

        int cursorX = x < 40 ? 0 : x > 1880 ? 1919 : 960;
        int cursorY = y < 40 ? 0 : y > 1040 ? 1079 : 540;
        check(controller.frame(m, .05f, cursorX, cursorY, 0, true) == 0, "pan camera");
    }

    auto [x,y] = screen(target);
    check(x >= 0 && x < 1920 && y >= 0 && y < 1080, "gate in viewport");
    check(controller.pick(x,y), "select Luoyang");
    check(!controller.pick(x,y), "pending confirmation locks selection");
    check(controller.answer(false), "cancel");
    check(controller.frame(m, .1f, 960, 540, 0, false) == 0 &&
        travel::distance(actor(), start) < .001f, "cancel keeps rider at Jianning");
    check(controller.command(SelectCity, 32) && controller.answer(true) && controller.command(Walking, 0),
        "walk to a listed city");
    for (int i = 0; i < 60; ++i) check(controller.frame(m, 1.f/60, 960, 540, 0, false) == 0, "walking");
    check(controller.command(Stop, 0) && !controller.command(Walking, 0), "stop on the way");
    check(controller.frame(m, .1f, 960, 540, 0, false) == 0 && !controller.command(Enter, 0), "no city on the road");
    check(controller.command(SelectCity, controller.command(HomeCity, 0)) && controller.answer(true), "return home");

    bool followed = false;
    for (int tick = 1; tick <= 36000; ++tick) {
        int state = controller.frame(m, 1.f/60, 960, 540, 0, false);
        check(state != 1, "the map must not end before entering a city");
        check(state >= 0, "route cancelled unexpectedly");
        auto [riderX,riderY] = screen(actor());
        if (travel::distance(actor(), start) > 8 &&
            std::abs(riderX-960) < 20 && std::abs(riderY-594) < 20) followed = true;

        if (state == 2) {
            check(controller.command(GateCity, 0) == travel::luoyang, "gate city");
            check(controller.command(Enter, 0) == 1 && controller.frame(m, .01f, 960, 540, 0, false) == 1 &&
                travel::reached() == travel::luoyang, "enter the city");
            check(followed, "camera follow");
            check(travel::distance(actor(), target) < .001f, "arrival position");
            check(controller.command(ReleaseGraphics, 0) && controller.command(ReleaseGraphics, 0),
                  "releasing twice is safe");
            commands.Reset();
            context.Reset();
            check(refs() == baseline, "closed scene retained the immediate context");
            check(travel::reached() == travel::luoyang, "graphics cleanup lost arrival");

            std::printf("Jianning -> Luoyang: arrival at tick %d, click (%ld,%ld)\n",tick,x,y);
            return;
        }
    }

    throw std::runtime_error("arrival timed out");
}

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) return 2;
    try {
        check_outing(argv[1]);
        check_travellers(argv[1]);
        return 0;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
}
