// Called from the combat thread. Never use the journal to choose or dispatch an action.
namespace battle_journal {
namespace plan = ::s8::battle_compare;

struct Caster {
  const void *unit{};
  int tactic{};
  std::uint64_t cast{};
};

struct History {
  std::uint64_t session = ~0ull;
  std::array<Caster, 61> area{};
  std::array<const void *, 61> objects{}, models{};
  std::array<unsigned, 61> generation{};
  std::array<plan::Forecast, 61> forecasts{};
  // Independent from the planner's eligibility and from its intended destination.
  std::array<plan::Forecast, 61> observed{}, accepted{};
  std::array<std::uint64_t, 61> wiped{};
  bool sight_set{}, sight{};
  // Previous defender decision only. Never consulted by movement or combat.
  std::vector<plan::Threat> previous_casts;
  std::vector<plan::SingleRange> previous_singles;
  std::uint64_t previous_decision{}, special_seen{};
  int previous_day = -1;
  const void *previous_root{};
  std::array<const void *, 61> previous_casters{}, previous_models{};
};

thread_local History history;

// 개발 모드(scripts\developer_mode 파일)에서만 기록한다. 일반 사용자 폴더에 비교 기록이 쌓이지 않게 한다.
bool enabled() noexcept {
  static const bool on = [] {
    wchar_t exe[MAX_PATH]{};
    const auto n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    return n && n < MAX_PATH &&
           GetFileAttributesW((std::filesystem::path(exe).parent_path() / L"scripts" / L"developer_mode").c_str()) !=
               INVALID_FILE_ATTRIBUTES;
  }();
  return on;
}

thread_local std::uint64_t decision{};
std::atomic<std::uint64_t> sequence{}, cast_number{}, decision_number{}, dropped{};

History &current() noexcept {
  if (history.session != battle_session_id) {
    history = {};
    history.session = battle_session_id;
  }

  return history;
}

// Keep one rotated file. On IO failure report a gap on the next successful write.
void append(const std::wstring &line, bool flush) {
  static const auto path = [] {
    wchar_t exe[MAX_PATH]{};
    const auto n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    return n && n < MAX_PATH ? std::filesystem::path(exe).parent_path() / L"scripts" / L"battle_ai_compare.log"
                             : std::filesystem::path{};
  }();
  static std::mutex lock;
  static std::ofstream stream;
  static std::uint64_t bytes{};
  std::lock_guard guard(lock);
  constexpr std::uint64_t limit = 16 * 1024 * 1024;

  if (!stream.is_open()) {
    std::error_code ec;
    bytes = std::filesystem::file_size(path, ec);
    if (ec) bytes = 0;
  }

  if (bytes >= limit) {
    stream.close();
    if (!MoveFileExW(path.c_str(), (path.wstring() + L".1").c_str(), MOVEFILE_REPLACE_EXISTING)) {
      ++dropped;
      return;
    }

    bytes = 0;
  }

  if (!stream.is_open()) stream.open(path, std::ios::binary | std::ios::app);
  if (!stream) {
    ++dropped;
    return;
  }

  const int count =
      WideCharToMultiByte(CP_UTF8, 0, line.data(), static_cast<int>(line.size()), nullptr, 0, nullptr, nullptr);
  if (count <= 0) {
    ++dropped;
    return;
  }

  std::string encoded(count, '\0');
  if (!WideCharToMultiByte(CP_UTF8, 0, line.data(), static_cast<int>(line.size()), encoded.data(), count,
      nullptr, nullptr)) {
    ++dropped;
    return;
  }

  stream.write(encoded.data(), count);
  bytes += count;
  if (flush) stream.flush();
  if (!stream) {
    stream.close();
    ++dropped;
  }
}

// Must be shared across record<F> instantiations, even when the first cast and
// first decision happen minutes apart.
ULONGLONG run_start() noexcept {
  static const auto started = GetTickCount64();
  return started;
}

template<class F> void record(const wchar_t *event, F fields) noexcept {
  if (!enabled())
    return;
  try {
    std::wostringstream out;
    out << L"run=" << GetCurrentProcessId() << L'-' << run_start() << L" seq=" << ++sequence << L" battle="
        << battle_session_id
        << L" decision=" << decision << L" dropped=" << dropped.load() << L" event=" << event;
    fields(out);
    out << L'\n';
    append(out.str(), !decision || std::wcscmp(event,L"end") == 0);
  } catch (...) { ++dropped; }
}

void report_exposure(std::uint64_t cast, int number, const void *unit, const void *model, plan::Point at,
                     unsigned before, unsigned after, bool found) noexcept {
  if (number < 1 || number > 60 || !before) return;

  auto &h = current();
  auto &f = h.forecasts[number];
  auto &seen = h.observed[number];
  auto &sent = h.accepted[number];
  const bool hit = found && after < before;
  if (!hit && !f.decision && !seen.decision && !sent.decision && found) return;

  const bool same = h.objects[number] == unit && h.models[number] == model;
  const bool pending = sent.decision && plan::same(sent.cell,at) && sent.generation == h.generation[number] && same;
  const auto &position = pending ? sent : seen;
  record(L"exposure", [&](auto &o) {
    o << L" cast=" << cast << L" unit=" << number << L" previous=" << f.decision << L" day=" << f.day
      << L" generation=" << f.generation << L" match=" << plan::match(f,h.generation[number],at,same)
      << L" expected=" << f.cell.x << L',' << f.cell.y << L" actual=" << at.x << L',' << at.y
      << L" known=" << f.risk.known() << L" nearest=" << f.risk.caster << L" range=" << f.risk.range
      << L" neighbors=" << f.risk.neighbors << L" safer=" << f.safer << L" lead=" << f.lead
      << L" paired=" << f.paired << L" found=" << found << L" hit=" << hit
      << L" loss=" << (hit ? before-after : 0) << L" wiped=" << (hit && !after)
      << L" snapshot=" << position.decision << L" source=" << (pending ? "accepted" : "observed")
      << L" position_match=" << plan::match(position,h.generation[number],at,same)
      << L" position_known=" << position.risk.known() << L" position_caster=" << position.risk.caster
      << L" position_neighbors=" << position.risk.neighbors << L" position_range=" << position.risk.range
      << L" position_exposed=" << plan::exposed_power(position.risk,before);
  });

  if (!same || !found || !after) {
    seen = {};
    sent = {};
  }

  if (!same || !found || !after || !plan::same(f.cell,at)) f = {};
}
} // namespace battle_journal
