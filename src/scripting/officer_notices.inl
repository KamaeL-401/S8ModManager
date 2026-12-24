// 장수 이름과 신분은 도시·평정의 게임 작업에서 읽고, 그리기 쪽에는 글자만 넘긴다.
std::atomic<bool> watch_ronin{false}, watch_officers{false};
struct OfficerNotice {
  std::wstring text;
  std::uint64_t until;
  bool ronin;
};
std::mutex officer_notice_lock;
std::vector<OfficerNotice> officer_notices;
std::atomic<bool> officer_notice_visible{false};

void update_officer_notices() {
  struct Entry { unsigned char role, force; };
  static std::array<Entry,5201> previous{};
  static std::uint64_t next_scan = 0;
  static std::uint32_t generation = 0;
  static std::byte *world = nullptr;
  static unsigned active = 0;
  const unsigned requested = (watch_ronin.load() ? 1u : 0u) | (watch_officers.load() ? 2u : 0u);
  if (!requested && !active) return;
  const auto now = GetTickCount64();
  if (now < next_scan && requested == active && generation == world_save_generation) return;
  next_scan = now + 1000;
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  const bool reset = root != world || generation != world_save_generation;
  if (reset || requested != active) {
    std::lock_guard lock(officer_notice_lock);
    officer_notices.clear();
    officer_notice_visible.store(false);
  }
  if (reset) {
    world = root;
    generation = world_save_generation;
    active = 0;
  }
  const auto reporting = active & requested;
  active = requested;
  if (!root || !active) return;
  std::vector<OfficerNotice> changes;
  for (unsigned id=1; id<previous.size(); ++id) {
    auto *person = item_detail::officer_at(root,id);
    Entry current{};
    if (person && native_field<std::uint16_t>(person,0x34)) {
      const auto role = native_field<void *>(person,0x10);
      const auto force = native_field<void *>(person,0x18);
      if (role) current.role = native_field<unsigned char>(role,8);
      if (force) current.force = native_field<unsigned char>(force,8);
    }
    const auto before = std::exchange(previous[id],current);
    if (!reporting || !before.role || !current.role || current.role == 14 || before.role == 14) continue;
    const bool appeared = current.role == 10 && (before.role == 11 || before.role == 12);
    const bool died = current.role == 13 && before.role <= 11;
    const bool recruited = current.role >= 2 && current.role <= 7 && current.force &&
                            (before.role == 10 || before.role == 11 || (before.force && before.force != current.force));
    if (!(appeared && (reporting & 1)) && !((died || recruited) && (reporting & 2))) continue;
    const auto *name = reinterpret_cast<const wchar_t *(*)(const void *)>(native_ui_module + 0x1713DB0)(person);
    if (name && *name)
      changes.push_back({std::wstring(appeared ? L"재야 등장   " : died ? L"사망   " : L"등용   ") + name,now+8000,appeared});
  }
  if (!changes.empty()) {
    std::lock_guard lock(officer_notice_lock);
    officer_notices.insert(officer_notices.end(),changes.begin(),changes.end());
    officer_notice_visible.store(true);
  }
}
