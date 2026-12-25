struct WorldEntityBinding {
  MemoryRef memory;
  std::uint16_t id, personalities[3];
};

static_assert(sizeof(WorldEntityBinding) == 24);

// Included by native_ui_services.inl. World entity references are resolved
// inside the existing admitted game callback, against its current publication.
std::optional<std::int64_t> invoke_world_service(Operation operation, std::uint64_t target,
                                                std::int64_t argument, void *data, std::uint32_t bytes) {
  if (operation == Operation::OpenPrivateRecruitment) {
    const bool training = argument == 1;
    if (target || (argument && !training) || !data || bytes != (training ? 3 : 5) * sizeof(std::uint32_t))
      return static_cast<int>(Status::InvalidApi);

    const auto *preview = static_cast<const std::uint32_t *>(data);
    const auto [money, cost, soldiers, recruits, capacity] =
        std::array{preview[0], preview[1], preview[2], training ? 0u : preview[3], training ? 0u : preview[4]};
    if (!tavern_click_context || private_recruitment_scene ||
        (training ? (!money || money > UINT16_MAX || cost >= soldiers || soldiers > 100) :
         (!cost || cost > money || !recruits || capacity > UINT16_MAX || recruits > capacity ||
           soldiers > capacity - recruits)))
      return 0;

    auto *handle = native_field<void **>(tavern_click_context, 0x1D8);
    auto *city_scene = native_field<void *>(*handle, 8);
    auto *manager = static_cast<std::byte *>(native_field<void *>(city_scene, 0x130)) + 0x10;
    opening_private_recruitment = true;
    reinterpret_cast<void (*)(void *, std::uint16_t)>(native_ui_module + 0x1576BC0)(tavern_click_context, 0x60);
    opening_private_recruitment = false;

    auto *scene = native_field<void *>(manager, 0x30);
    if (!scene || native_field<std::uintptr_t>(scene, 0) != native_ui_module + 0x2698E98)
      return 0;

    private_recruitment_scene = scene;
    auto *layout = native_field<void *>(scene, 0x20);
    auto *consumption = layout ? static_cast<std::byte *>(native_field<void *>(layout, 0x218)) : nullptr;
    auto *prediction = layout ? static_cast<std::byte *>(native_field<void *>(layout, 0x220)) : nullptr;

    if (!consumption || !prediction) {
      native_field<int>(scene, 0x30) = 2;
      return 0;
    }

    consumption += 0x140;
    prediction += 0x140;
    auto set = reinterpret_cast<void (*)(void *, int, const wchar_t *, bool)>(native_ui_module + 0x1D17190);
    auto color = reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x1D17280);

    if (training) {
      set(consumption, 2, L"사병 훈련", true);
      for (const int slot : {11, 12, 14, 17})
        set(consumption, slot, L"", true);
      set(prediction, 7, L"훈련도", true);
      set(prediction, 8, std::to_wstring(cost).c_str(), true);
      set(prediction, 10, std::to_wstring(soldiers).c_str(), true);
      set(prediction, 11, (L"(+" + std::to_wstring(soldiers - cost) + L")").c_str(), true);
      set(prediction, 1, L"보유 사병", true);
      set(prediction, 2, std::to_wstring(money).c_str(), true);
      set(prediction, 4, L"", true);
      set(prediction, 5, L"", true);
      for (const int slot : {10, 11})
        color(prediction, slot, 7);

      return 1;
    }

    set(consumption, 11, L"금", true);
    set(consumption, 12, std::to_wstring(money).c_str(), true);
    set(consumption, 14, std::to_wstring(money - cost).c_str(), true);
    set(consumption, 17, (L"(-" + std::to_wstring(cost) + L")").c_str(), true);
    set(prediction, 7, L"보유 사병", true);
    set(prediction, 8, std::to_wstring(soldiers).c_str(), true);
    set(prediction, 10, std::to_wstring(soldiers + recruits).c_str(), true);
    set(prediction, 11, (L"(+" + std::to_wstring(recruits) + L")").c_str(), true);
    set(prediction, 1, L"남은 정원", true);
    set(prediction, 2, std::to_wstring(capacity - soldiers).c_str(), true);
    set(prediction, 4, std::to_wstring(capacity - soldiers - recruits).c_str(), true);
    set(prediction, 5, (L"(-" + std::to_wstring(recruits) + L")").c_str(), true);
    for (const int slot : {10, 11})
      color(prediction, slot, 7);
    for (const int slot : {4, 5})
      color(prediction, slot, 9);

    return 1;
  }

  if (operation == Operation::ShowRecruitmentResult) {
    if (!target || target > UINT16_MAX || argument <= 0 || data || bytes)
      return static_cast<int>(Status::InvalidApi);

    void *officer;
    {
      std::lock_guard lock(native_ui_mutex);
      if (static_cast<std::uint64_t>(argument) != game_publication.epoch)
        return static_cast<int>(Status::StaleSession);
      if (!game_publication.ready || game_publication.protagonist_id == UINT16_MAX)
        return static_cast<int>(Status::InvalidBinding);

      auto *root = *reinterpret_cast<void **>(native_ui_module + 0x2E98BC8);
      officer = native_field<void *>(root, 0xE0);
    }

    const auto id = native_field<std::uint16_t>(officer, 8);
    auto *messages = reinterpret_cast<void *>(native_ui_module + 0x2C64650);
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1720240)(messages);
    native_field<std::uint16_t>(messages, 0x2B48) = id;
    native_field<std::uint16_t>(messages, 0x2B4A) = id;
    native_field<std::uint32_t>(messages, 0x1720) = static_cast<std::uint32_t>(target);
    native_field<std::uint64_t>(messages, 0x1724) = 0;
    native_field<std::uint64_t>(messages, 0x172C) = 0;
    auto *scene = reinterpret_cast<void *(*)(void *, std::uint32_t)>(native_ui_module + 0x171CEC0)(
        messages, 0x5304B);
    if (!scene)
      return 0;

    const struct alignas(16) {
      std::uint64_t pose;
      void *speaker;
      void *subject;
    } presentation{0x43, officer, officer};

    // Waits until the player closes the line; the city menu rebuilds meanwhile and dispatches.
    const DispatchYield yield;
    reinterpret_cast<void (*)(std::uint16_t, void *, const void *)>(native_ui_module + 0x5960A0)(
        id, scene, &presentation);
    return 1;
  }

  if (operation == Operation::GetWorldContext) {
    struct WorldContext {
      std::uint64_t epoch;
      std::uint16_t protagonist, reserved;
      std::uint32_t save_generation;
    };

    static_assert(sizeof(WorldContext) == 16);
    if (!data || bytes != sizeof(WorldContext) || target || argument)
      return static_cast<int>(Status::InvalidApi);

    std::lock_guard lock(native_ui_mutex);
    *static_cast<WorldContext *>(data) = {
      game_publication.epoch, game_publication.protagonist_id, 0,
                                        world_save_generation
    };

    return 0;
  }

  if (operation == Operation::AddFriendshipTokens) {
    struct TokenChange { std::int32_t delta; std::uint32_t show_message; };
    if (!data || bytes != sizeof(TokenChange) || argument <= 0)
      return static_cast<int>(Status::InvalidApi);

    const auto change = *static_cast<const TokenChange *>(data);
    if (change.show_message > 1)
      return static_cast<int>(Status::InvalidApi);

    {
      std::lock_guard lock(native_ui_mutex);
      if (static_cast<std::uint64_t>(argument) != game_publication.epoch)
        return static_cast<int>(Status::StaleSession);
      if (!game_publication.ready || game_publication.protagonist_id == 0xFFFF ||
          target == 0 || target != game_publication.protagonist_id)
        return static_cast<int>(Status::InvalidBinding);
    }

    // Global protagonist resource operation. The native routine checks its
    // scenario object and clamps tokens to 0..65535; zero delta is ignored.
    reinterpret_cast<void (*)(std::int32_t, std::uint8_t, std::int32_t)>(native_ui_module + 0x1727130)(
        change.delta, static_cast<std::uint8_t>(change.show_message), 0);
    return 0;
  }

  if (operation == Operation::ReadPlayerPrivilege) {
    std::lock_guard lock(native_ui_mutex);
    if (argument <= 0 || static_cast<std::uint64_t>(argument) != game_publication.epoch)
      return static_cast<int>(Status::StaleSession);
    if (!game_publication.ready || target != game_publication.protagonist_id)
      return static_cast<int>(Status::InvalidBinding);

    auto *root = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
    return native_field<std::uint8_t>(root, 0xEA);
  }

  const bool dialogue = operation == Operation::ShowOfficerDialogue;
  const bool city_name = operation == Operation::ReadCityName;
  const bool officer_name = operation == Operation::ReadOfficerName;
  const bool read_name = city_name || officer_name;
  if (operation != Operation::ResolveOfficer && operation != Operation::ResolveCity && !dialogue && !read_name)
    return std::nullopt;

  using EntityBinding = WorldEntityBinding;
  static_assert(sizeof(EntityBinding) == 24);
  if (!data || argument <= 0 || (!dialogue && !read_name && bytes != sizeof(EntityBinding)) ||
      (read_name && (bytes < 2 || bytes > 8192 || bytes % sizeof(wchar_t))))
    return static_cast<int>(Status::InvalidApi);

  if (dialogue && (bytes < sizeof(wchar_t) || bytes > 1024 || bytes % sizeof(wchar_t) ||
                   wcsnlen_s(static_cast<const wchar_t *>(data), bytes / sizeof(wchar_t)) + 1 !=
                       bytes / sizeof(wchar_t)))
    return static_cast<int>(Status::InvalidApi);

  const auto session = static_cast<std::uint64_t>(argument);
  {
    std::lock_guard lock(native_ui_mutex);
    if (session != game_publication.epoch)
      return static_cast<int>(Status::StaleSession);
    if (!game_publication.ready || game_publication.protagonist_id == 0xFFFF)
      return static_cast<int>(Status::InvalidBinding);
  }

  EntityBinding dialogue_binding{};
  auto &output = dialogue || read_name ? dialogue_binding : *static_cast<EntityBinding *>(data);
  output = {};
  const bool officer = operation != Operation::ResolveCity && !city_name;
  if (target < 1 || target > (officer ? 5200u : static_cast<unsigned>(native_max_city_id())))
    return 0;

  std::uintptr_t root = 0, record = 0;
  SIZE_T copied = 0;
  if (!s8::platform::windows::read_self(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8),
                         &root, sizeof(root), &copied) || !root)
    return static_cast<int>(Status::InvalidBinding);

  // These are the game's ID-indexed PersonData / CityData pointer tables.
  const auto slot = root + (officer ? std::size_t{0x21BDF0} : native_city_offset()) + target * sizeof(void *);
  if (!s8::platform::windows::read_self(reinterpret_cast<void *>(slot), &record, sizeof(record), &copied))
    return static_cast<int>(Status::InvalidBinding);
  if (!record)
    return 0;

  std::array<std::byte, 0xA0> image{};
  if (!s8::platform::windows::read_self(reinterpret_cast<void *>(record), image.data(),
                         officer ? image.size() : 0x10, &copied))
    return static_cast<int>(Status::InvalidBinding);

  std::uintptr_t vtable = 0;
  std::uint16_t id = 0;
  std::memcpy(&vtable, image.data(), sizeof(vtable));
  std::memcpy(&id, image.data() + 8, officer ? 2 : 1);
  if (vtable != native_ui_module + (officer ? 0x2688548 : 0x2689638) || id != target)
    return 0;

  // PersonData::IsValid checks the defined record, not whether it is alive.
  const auto valid = reinterpret_cast<bool (*)(void *)>(
      native_ui_module + (officer ? 0x16F8A40 : 0x1704940));
  if (!valid(reinterpret_cast<void *>(record)))
    return 0;

  if (officer_name) {
    const auto *name = reinterpret_cast<const wchar_t *(*)(const void *)>(
        native_ui_module + 0x1713DB0)(reinterpret_cast<const void *>(record));
    const auto capacity = bytes / sizeof(wchar_t);
    const auto length = wcsnlen_s(name, capacity);
    if (length >= capacity)
      return static_cast<int>(Status::InvalidApi);

    auto *output_name = static_cast<wchar_t *>(data);
    if (length)
      std::memcpy(output_name, name, length * sizeof(wchar_t));
    output_name[length] = L'\0';

    return static_cast<std::int64_t>(length);
  }

  if (city_name && target > s8::domain::CITY_NAMES.size()) {
    // city_links.cpp publishes the configured name in the game's UI text table.
    // Display ID 52 belongs to Jianye, so the first added city uses display ID 53.
    std::uint16_t display = 0;
    std::memcpy(&display, image.data() + 0xA, sizeof(display));
    auto *header = read_native<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2C64390)).value_or(nullptr);
    if (!header || display != target + 1)
      return 0;

    const unsigned index = 9079u + display - 53u;
    const auto count = read_native<std::uint16_t>(header + 8).value_or(0);
    const auto stride = read_native<std::uint16_t>(header + 0xA).value_or(0);
    const auto start = read_native<std::uint32_t>(header + 0x10).value_or(0);
    if (index >= count || stride < sizeof(std::uint32_t) || !start)
      return 0;

    auto *table = header + start;
    const auto offset = read_native<std::uint32_t>(table + index * stride).value_or(0);
    if (!offset)
      return 0;

    // City names are published in a 32-character buffer by the city expansion.
    const auto name = read_native<std::array<wchar_t, 32>>(table + offset);
    if (!name)
      return 0;

    const auto length = wcsnlen_s(name->data(), name->size());
    if (length == name->size() || length >= bytes / sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);

    std::copy_n(name->data(), length + 1, static_cast<wchar_t *>(data));
    return length;
  }

  if (city_name) {
    const auto name = s8::domain::CITY_NAMES[target - 1];
    const int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, name.data(),
                                           static_cast<int>(name.size()), nullptr, 0);
    if (length == 0 || static_cast<std::size_t>(length) >= bytes / sizeof(wchar_t))
      return static_cast<int>(Status::InvalidApi);

    auto *output_name = static_cast<wchar_t *>(data);
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, name.data(),
                        static_cast<int>(name.size()), output_name, length);
    output_name[length] = L'\0';

    return length;
  }

  if (officer && !dialogue) {
    for (unsigned index = 0; index < 3; ++index) {
      std::uintptr_t personality = 0;
      std::memcpy(&personality, image.data() + 0x88 + index * sizeof(void *), sizeof(personality));
      if (personality && !s8::platform::windows::read_self(reinterpret_cast<void *>(personality + 8),
                                           &output.personalities[index], sizeof(std::uint16_t), &copied))
        return static_cast<int>(Status::InvalidBinding);
    }
  }

  output.memory = {record, session};
  output.id = id;
  if (dialogue) {
    // AF0B0 resolves the speaker from AF530's second argument. Personality 0
    // takes its non-trait branch: no badge and no trait-configured voice.
    using ShowDialogue = void (*)(std::uint16_t, std::uint16_t, const wchar_t *,
                                  std::uint16_t, std::uintptr_t, std::uintptr_t, std::uintptr_t, bool);
    LARGE_INTEGER before{}, after{};
    QueryPerformanceCounter(&before);
    const DispatchYield yield;
    reinterpret_cast<ShowDialogue>(native_ui_module + 0xAF530)(
        0, id, static_cast<const wchar_t *>(data), 0, 0, 0, 0, false);
    QueryPerformanceCounter(&after);
    battle_presentation_ticks += after.QuadPart - before.QuadPart;
  }

  return 1;
}

// Officer eligibility and the five domestic execution requests share admission.
// City execution requirements are checked separately after officer eligibility.
std::optional<std::int64_t> invoke_officer_action_service(Operation operation, std::uint64_t target,
                                                        std::int64_t argument, void *data, std::uint32_t bytes) {
  const bool executing = operation == Operation::RequestDomesticActivity;
  if (operation != Operation::QueryOfficerActionAvailability && !executing)
    return std::nullopt;

  struct Result { std::int32_t status, reason; };
  struct Request {
    std::uint64_t session;
    Result result;
  };

  struct ExecutionRequest {
    Request availability;
    std::int32_t status, target_condition, target_reason;
    std::uint32_t reserved;
  };

  static_assert(sizeof(Result) == 8 && sizeof(Request) == 16 && sizeof(ExecutionRequest) == 32);

  if (!data || bytes != (executing ? sizeof(ExecutionRequest) : sizeof(Request)) || argument < 1 || argument > 100 ||
      (executing && argument != 1 && argument != 11 && argument != 21 && argument != 31 && argument != 41))
    return static_cast<int>(Status::InvalidApi);

  auto &request = executing ? static_cast<ExecutionRequest *>(data)->availability : *static_cast<Request *>(data);
  if (!request.session || request.session > INT64_MAX)
    return static_cast<int>(Status::InvalidApi);

  WorldEntityBinding binding{};
  const auto status = invoke_world_service(Operation::ResolveOfficer, target,
                                           static_cast<std::int64_t>(request.session), &binding, sizeof(binding));
  if (*status <= 0)
    return *status == 0 ? static_cast<int>(Status::InvalidBinding) : *status;

  std::uintptr_t root = 0, action = 0, role = 0;
  SIZE_T copied = 0;
  if (!s8::platform::windows::read_self(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8),
                         &root, sizeof(root), &copied) || !root ||
      !s8::platform::windows::read_self(reinterpret_cast<void *>(root + 0x5469E0 + argument * 8),
                         &action, sizeof(action), &copied) || !action ||
      !s8::platform::windows::read_self(reinterpret_cast<void *>(binding.memory.address + 0x10),
                         &role, sizeof(role), &copied) || !role)
    return static_cast<int>(Status::InvalidBinding);

  // The game check dereferences the role before its switch. Admit the live
  // role and action record here, before entering that native routine.
  const auto valid = [](std::uintptr_t record) {
    auto **object = reinterpret_cast<void ***>(record);
    return reinterpret_cast<bool (*)(void *)>((*object)[9])(object);
  };

  if (!valid(role) || !valid(action) || native_field<std::uint8_t>(reinterpret_cast<void *>(action), 8) != argument)
    return static_cast<int>(Status::InvalidBinding);

  // REA: RCX=result, RDX=action, R8=officer, R9 unused; stack arguments
  // are an explanation string slot and the suppress-explanation byte.
  // Suppression skips the global message formatting and string output paths.
  using Query = Result *(*)(Result *, void *, void *, std::uintptr_t, const wchar_t **, std::uint8_t);
  const wchar_t *explanation = nullptr;
  reinterpret_cast<Query>(native_ui_module + 0x17A8660)(
      &request.result, reinterpret_cast<void *>(action), reinterpret_cast<void *>(binding.memory.address),
      0, &explanation, 1);

  if (!executing)
    return 0;

  auto &execution = *static_cast<ExecutionRequest *>(data);
  execution.status = 2; // Officer action requirements rejected.
  execution.target_condition = 0;
  execution.target_reason = 0;
  execution.reserved = 0;
  if (request.result.status != 3)
    return 0;

  execution.status = 3; // Current city requirements rejected.
  auto *officer = reinterpret_cast<void *>(binding.memory.address);
  auto *city = reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x1706E20)(officer);
  if (!city || !reinterpret_cast<bool (*)(void *)>(native_ui_module + 0x1704940)(city))
    return 0;

  // REA 1443FF0 -> 17A8930: two unused slots precede the explanation slot.
  // Preserve the city's independent result pair instead of translating it
  // into the officer availability enum. Five is the city's allowed status.
  using CheckCity = Result *(*)(Result *, void *, void *, std::uintptr_t, std::uintptr_t, const wchar_t **);
  Result city_result{};
  reinterpret_cast<CheckCity>(native_ui_module + 0x17A8930)(
      &city_result, city, reinterpret_cast<void *>(action), 0, 0, &explanation);
  execution.target_condition = city_result.status;
  execution.target_reason = city_result.reason;
  if (city_result.status != 5)
    return 0;

  // 17A8B10 accepts the game's empty participant list and two empty callback
  // objects. REA 1AD90 handles a null list token; callbacks use slot +38 only.
  struct Participants {
    std::uintptr_t vtable;
    void *token;
  } participants{native_ui_module + 0x2578A30, nullptr};

  struct EmptyCallback { std::uint64_t slots[8]{}; } before, after;
  static_assert(sizeof(Participants) == 16 && sizeof(EmptyCallback) == 64);

  using Execute = void (*)(void *, std::uint8_t, void *, Participants *, void *, EmptyCallback *, EmptyCallback *);
  reinterpret_cast<Execute>(native_ui_module + 0x17A8B10)(
      city, static_cast<std::uint8_t>(argument), officer, &participants, nullptr, &before, &after);
  execution.status = 1; // Invoked; this is not a promise of a particular stat delta.

  return 0;
}

// Defined in ai_services.inl; declared here so entity_data_services.inl links to the same functions.
void *ai_world();
void *ai_force_of(void *city);
bool ai_allied(void *one, void *other);

#include "entity_data_services.inl"
#include "political_services.inl"
#include "ai_services.inl"
#include "march_services.inl"
#include "recruitment_services.inl"
