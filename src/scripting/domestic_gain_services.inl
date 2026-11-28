// 내정 결과값 계산(1798550)에 세력별 가산을 붙인다. 지금은 치안만 쓴다(풍운 고유 기법 「안민정치」).
// 1798550(도시, 명령 종류, …, 인자 일곱)은 명령을 마친 뒤의 값을 돌려주고, 부른 쪽(내정 실행 17A9A84)이
// 그 값에서 지금 값(179CF30)을 빼 오른 양을 정한다. 화면 숫자도 그 양에서 나오므로 여기서 바꾸면 표시와 실제가 같다.
// 명령 종류는 17859D0 이 값 종류로 바꾼다(3 개발, 4 상업, 5 치안, 6 기술, 7 방어).
// 2026-11-27 영안에서 쟀다: 보수(명령 21)가 7, 공방 기술 기준선 +29 가 장인방 +10% 로 +31 이 되어 6 이 기술.
ui_detail::Hook domestic_result_hook{};

// 세력마다 치안 가산: 아래 8비트 비율(%), 그 위 8비트 상한(이 값 미만일 때만, 가산분은 이 값까지).
std::array<std::atomic<std::uint32_t>, max_force_id + 1> force_order_bonus{};

constexpr std::uint8_t public_order_value = 5;

// 구주의 번영 시설: 도시·값 종류(3 개발 … 7 방어)마다 가산. 아래 8비트 비율(%), 그 위 32비트 한도(값은 이 값을 넘지 않는다).
// 오른 양의 원본(시설·기법 가산 전)에 곱한다. 세력 치안 가산(안민정치)과는 따로 더한다(기획서: 서로 곱하지 않는다).
constexpr int max_city_id = 63, first_value_kind = 3, last_value_kind = 7;
std::array<std::array<std::atomic<std::uint64_t>, last_value_kind + 1>, max_city_id + 1> city_domestic_bonus{};

int work_city_number(void *city); // work_research_tab.inl

std::uint8_t city_force_id(void *city) {
  auto *district = reinterpret_cast<std::byte *(*)(void *)>(native_ui_module + 0x170EA50)(city);
  auto *force = district ? read_native<std::byte *>(district + 0x10).value_or(nullptr) : nullptr;
  if (!force || read_native<std::uintptr_t>(force).value_or(0) != native_ui_module + 0x2688C98)
    return 0;
  const auto id = read_native<std::uint8_t>(force + 8).value_or(0);
  return id <= max_force_id ? id : 0;
}

// 풍운 연구·구주의 번영 건설이 빌린 내정 실행은 도시 값을 올리지 않는다(work_research_tab.inl).
std::optional<std::uint32_t> work_forecast_override(void *city, std::uint8_t category, void *partner);

std::uint64_t domestic_result(void *city, std::uint64_t kind, std::uint64_t third, std::uint64_t fourth,
                              std::uint64_t fifth, std::uint64_t sixth, std::uint64_t seventh) {
  using Original = std::uint64_t (*)(void *, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                                     std::uint64_t, std::uint64_t);
  const auto result = reinterpret_cast<Original>(domestic_result_hook.original)(city, kind, third, fourth, fifth,
                                                                                 sixth, seventh);
  if (const auto borrowed = work_forecast_override(city, static_cast<std::uint8_t>(kind),
                                                  reinterpret_cast<void *>(fourth)))
    return (result & ~0xFFFFFFFFull) | *borrowed;
  const auto value_kind = reinterpret_cast<std::uint8_t (*)(std::uint32_t)>(native_ui_module + 0x17859D0)(
      static_cast<std::uint8_t>(kind));
  if (!city || value_kind < first_value_kind || value_kind > last_value_kind)
    return result;
  const int current = static_cast<int>(
      reinterpret_cast<std::uint32_t (*)(void *, std::uint32_t)>(native_ui_module + 0x179CF30)(
          city, static_cast<std::uint8_t>(kind)));
  const int original = static_cast<int>(static_cast<std::uint32_t>(result));
  const int gain = original - current;
  if (gain <= 0)
    return result;
  int after = original;
  if (value_kind == public_order_value) {
    const auto force = city_force_id(city);
    const auto bonus = force ? force_order_bonus[force].load(std::memory_order_relaxed) : 0;
    const int percent = static_cast<int>(bonus & 0xFF), ceiling = static_cast<int>((bonus >> 8) & 0xFF);
    if (percent && current < ceiling)
      after += std::max(0, std::min((gain * percent + 50) / 100, ceiling - after));
  }
  const int number = work_city_number(city);
  const auto facility = number > 0 && number <= max_city_id
                            ? city_domestic_bonus[number][value_kind].load(std::memory_order_relaxed) : 0;
  const int percent = static_cast<int>(facility & 0xFF);
  const auto ceiling = static_cast<std::int64_t>(facility >> 8);
  if (percent) // 기획서: 시설 가산분은 내림
    after += static_cast<int>(std::max<std::int64_t>(0, std::min<std::int64_t>(gain * percent / 100, ceiling - after)));
  return after != original ? (result & ~0xFFFFFFFFull) | static_cast<std::uint32_t>(after) : result;
}

void install_domestic_gain(std::uintptr_t module) {
  if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + 0x1798550),
                                               reinterpret_cast<void *>(&domestic_result))) {
    domestic_result_hook = *hook;
    if (ui_detail::enable_hook(domestic_result_hook) != 0)
      domestic_result_hook = {};
  }
}

std::optional<std::int64_t> invoke_domestic_gain_service(Operation operation, std::uint64_t target,
                                                         std::int64_t argument) {
  if (operation == Operation::SetCityDomesticBonus) {
    // target: 도시 번호(0 이면 모두 지움). argument: 값 종류 | 비율 << 8 | 한도 << 16.
    if (target == 0) {
      for (auto &city : city_domestic_bonus)
        for (auto &each : city)
          each.store(0, std::memory_order_relaxed);
      return 0;
    }
    const int kind = static_cast<int>(argument & 0xFF), percent = static_cast<int>((argument >> 8) & 0xFF);
    const auto ceiling = static_cast<std::uint64_t>(argument) >> 16;
    if (target > max_city_id || argument < 0 || kind < first_value_kind || kind > last_value_kind || percent > 100 ||
        ceiling > 0xFFFFFFFFull)
      return static_cast<int>(Status::InvalidApi);
    city_domestic_bonus[target][kind].store(static_cast<std::uint64_t>(percent) | ceiling << 8, std::memory_order_relaxed);
    return 0;
  }
  if (operation != Operation::SetForcePublicOrderBonus)
    return std::nullopt;
  if (target == 0) {
    for (auto &each : force_order_bonus)
      each.store(0, std::memory_order_relaxed);
    return 0;
  }
  if (target > max_force_id || argument < 0 || (argument & 0xFF) > 100 || ((argument >> 8) & 0xFF) > 100)
    return static_cast<int>(Status::InvalidApi);
  force_order_bonus[target].store(static_cast<std::uint32_t>(argument) & 0xFFFF, std::memory_order_relaxed);
  return 0;
}
