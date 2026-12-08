#include "travel_plans.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <filesystem>
#include <istream>
#include <mutex>
#include <ostream>

namespace s8::pungun::cities {
  namespace {
    using Ptr = std::uintptr_t;
    // 도시 화면에 머무는 동안 왕복 한 번(2000)에 드는 실제 시간. 기획서의 「월간 이동량은 시험으로 정한다」
    // 에 따른 첫 시험값이다. 지도 위 이웃 도시 왕복이 대략 이 정도 걸린다.
    constexpr double cityRoundTripSeconds = 240.0;
    constexpr std::uint32_t tag = 0x31565254u; // "TRV1"
    std::mutex guard;
    TravelPlans plans;
    ULONGLONG touched = 0; // 진척을 마지막으로 맞춘 때
    std::atomic<bool> monthTurn{};

    Ptr world() {
      const auto game = reinterpret_cast<Ptr>(GetModuleHandleW(nullptr));
      return *reinterpret_cast<const Ptr *>(game + 0x2e98bc8);
    }
    int date() {
      const Ptr w = world();
      return w ? *reinterpret_cast<const unsigned short *>(w + 0x72d0) * 12 + *reinterpret_cast<const unsigned char *>(w + 0x72d2)
               : 0;
    }
    // 지난번 이후 흐른 시간만큼 모든 여정을 앞으로 민다. 지도가 열려 있으면 지도가 진척을 직접 쓰므로
    // 그 사이 시간은 다음 기록 때 버린다(S8TravelPlanned 가 touched 를 새로 맞춘다).
    void advance() {
      const ULONGLONG now = GetTickCount64();
      if (touched) {
        const int step = static_cast<int>((now - touched) / 1000.0 / cityRoundTripSeconds * 2000);
        if (step > 0)
          for (auto &p : plans)
            p.progress = std::min(2000, p.progress + step);
        if (step <= 0)
          return;
      }
      touched = now;
    }
    bool sane(const TravelPlan &p) {
      return p.officer >= 1 && p.officer <= 5200 && p.home >= 1 && p.home <= 65 && p.goal >= 1 && p.goal <= 65 &&
             p.goal != p.home && p.month > 0 && p.progress >= 0 && p.progress <= 2000;
    }
  } // namespace

  TravelPlans travel_plan_snapshot() {
    std::lock_guard lock(guard);
    advance();
    return plans;
  }
  void restore_travel_plans(TravelPlans value) {
    std::lock_guard lock(guard);
    plans = std::move(value);
    touched = GetTickCount64();
  }
  void write_travel_plans(std::ostream &out, const TravelPlans &list) {
    const std::uint32_t header[]{tag, static_cast<std::uint32_t>(list.size())};
    out.write(reinterpret_cast<const char *>(header), sizeof(header));
    if (!list.empty())
      out.write(reinterpret_cast<const char *>(list.data()), list.size() * sizeof(TravelPlan));
  }
  // 블록이 없는 옛 곁 파일이면 빈 목록으로 둔다.
  void read_travel_plans(std::istream &in) {
    std::uint32_t header[2]{};
    TravelPlans list;
    if (in.read(reinterpret_cast<char *>(header), sizeof(header)) && header[0] == tag && header[1] <= 5200) {
      list.resize(header[1]);
      if (!list.empty() && !in.read(reinterpret_cast<char *>(list.data()), list.size() * sizeof(TravelPlan)))
        list.clear();
      std::erase_if(list, [](const TravelPlan &p) { return !sane(p); });
    }
    restore_travel_plans(std::move(list));
  }

  void note(const char *text, int a, int b, int c);
  void begin_travel_month_turn() { monthTurn = true; }
  void end_travel_month_turn() { monthTurn = false; }

  bool travelling(int officer) {
    std::lock_guard lock(guard);
    advance();
    const int month = date();
    const bool turn = monthTurn.load();
    const bool away = std::ranges::any_of(plans, [&](const TravelPlan &p) {
      return p.officer == officer && (p.month == month || (turn && p.month == month - 1)) && p.progress > 0 &&
             p.progress < 2000;
    });
    // 후보에서 뺀 장수를 달마다 한 번 남긴다(cities.log).
    static std::vector<std::pair<int, int>> noted;
    if (away && std::ranges::find(noted, std::pair{officer, month}) == noted.end()) {
      noted.emplace_back(officer, month);
      note("travel-excluded", officer, month, turn);
    }
    return away;
  }

  void note(const char *text, int a, int b, int c) {
    wchar_t path[MAX_PATH]{};
    HMODULE self{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&note), &self) ||
        !GetModuleFileNameW(self, path, MAX_PATH))
      return;
    FILE *file{};
    const auto log = std::filesystem::path(path).parent_path() / L"cities.log";
    if (_wfopen_s(&file, log.c_str(), L"ab") == 0 && file) {
      std::fprintf(file, "%s %d %d %d\r\n", text, a, b, c);
      std::fclose(file);
    }
  }

  // 지도가 장수를 그릴 때 묻는다. 이번 달·같은 출발 도시의 여정이 있으면 목적지와 진척을 돌려준다.
  extern "C" __declspec(dllexport) int S8TravelPlan(int officer, int home, int *goal, int *progress) {
    std::lock_guard lock(guard);
    advance();
    const int month = date();
    for (const auto &p : plans)
      if (p.officer == officer && p.home == home && p.month == month) {
        *goal = p.goal;
        *progress = p.progress;
        return 1;
      }
    return 0;
  }
  // 지도가 장수를 움직일 때마다 알린다. 왕복을 마친 여정(2000)도 남겨 두어 다음 출발 전까지 집에 있게 한다.
  extern "C" __declspec(dllexport) void S8TravelPlanned(int officer, int home, int goal, int progress) {
    std::lock_guard lock(guard);
    advance();
    touched = GetTickCount64();
    const TravelPlan next{officer, home, goal, date(), std::clamp(progress, 0, 2000)};
    if (!sane(next))
      return;
    std::erase_if(plans, [&](const TravelPlan &p) { return p.officer == officer; });
    plans.push_back(next);
  }
} // namespace s8::pungun::cities
