// The work-support screen (임무지원, WorkSuggestSelectWindow) gets a third tab, 「고급 연구」, after the
// game's own 임무 and 단련. See docs/research/work-suggest-window.md.
//
// The tab strip (CCmnTabParts) is built from an array of label strings and a count (162DCE0, called at
// 1E9E1D6 with the window as owner); that function is already hooked for the options screen. The window's tab handler (vf 0x308 = 1E9A670) reads the pressed
// button's index (+88) and returns without doing anything when it is above 1, so the third tab is ours.
//
// A protagonist who governs the city gets the work-order window instead (임무명령, WorkDecideSelectWindow): the
// same base, its own build (1E9F3A0) and tab handler (1E9E6E0, which also leaves an index above 1 alone), and
// cards whose button reads 「선택」. There the tab is where the governor sets each card's target.
constexpr std::uintptr_t work_suggest_vtable = 0x271AAD8, work_decide_vtable = 0x271B040;
constexpr std::size_t work_first_card = 0x1D8, work_last_card = 0x220; // 임무 1..5, then 단련 1..5

ui_detail::Hook work_decide_tab_hook{}, work_decide_build_hook{}, work_select_hook{}, work_detail_callback_hook{},
    work_refresh_hook{}, work_suggest_fill_hook{};
ui_detail::Hook work_reset_hook{}, work_tab_changed_hook{}, work_build_hook{}, work_apply_hook{}, work_callback_hook{},
    work_assign_hook{}, work_name_hook{}, work_commit_hook{}, work_evaluate_hook{}, work_exec_person_hook{},
    officer_work_name_hook{}, officer_order_name_hook{}, work_exec_exit_hook{}, work_exec_name_hook{}, work_result_hook{}, work_coop_hook{},
    work_facility_hook{}, work_rate_hook{};
std::atomic<int> work_research_tab{-1}; // the tab's index in the window built last; the 단련 tab is not always there

bool is_work_suggest_window(void *window) {
  std::uintptr_t vtable = 0;
  return window && guarded_copy(&vtable, window, sizeof(vtable)) &&
         (vtable == native_ui_module + work_suggest_vtable || vtable == native_ui_module + work_decide_vtable);
}

// Called from the tab strip's one hook (options_set_tabs): the labels to build with, and the count raised by one.
const wchar_t *const *work_tab_labels(void *owner, const wchar_t *const *labels, std::uintptr_t &count) {
  static const wchar_t *extended[4];
  if (!labels || count < 1 || count > 2 || !is_work_suggest_window(owner))
    return labels;
  std::copy_n(labels, count, extended);
  extended[count] = L"연구"; // two letters, as the game's 임무 and 단련
  extended[count + 1] = L"건설"; // 구주의 번영: 공사 중인 시설의 건설 임무(카드 5~9)
  work_research_tab.store(static_cast<int>(count), std::memory_order_release);
  count += 2;
  return extended;
}

// The window's parts hang on 31 numbered slots (1D13E60, already hooked for menus, takes their 0x60-byte
// descriptions) and every one is taken,
// so ten more are appended, copies of the slots of the five 임무 cards (15..19): same places, same size.
// A card's number 0..4 is the mod's research track (0 비책연구, 1 방책연구, 2 기법연구, 3 비책준비, 4 방책준비); on
// screen each 준비 stands right of its 연구 and 기법연구 last. Cards 5..9 are the 건설 tab's: the city's construction
// cards 0..4 (0 특수 건설, 1~4 기존 증축), left to right.
constexpr int work_game_slots = 0x1F, work_research_cards = 5, work_all_cards = 10, work_copied_slot = 15;
constexpr std::size_t work_slot_size = 0x60, work_card_size = 0x2398;
constexpr int work_card_column[work_all_cards]{0, 2, 4, 1, 3, 0, 1, 2, 3, 4}; // which 임무 card's place each takes
constexpr int work_card_x[work_all_cards]{123, 801, 1479, 462, 1140, 123, 462, 801, 1140, 1479},
              work_card_y = 204; // table 2C4E1B0
const wchar_t *const work_research_titles[work_all_cards]{L"비책연구", L"방책연구", L"기법연구", L"비책준비",
                                                          L"방책준비", L"특수 건설", L"기존 증축", L"기존 증축",
                                                          L"기존 증축", L"기존 증축"};
// Pictures the game already has (part 9 of a card, 5C6 + kind): the 지력 and 정치 pictures of the 단련 tab and the
// 기술 card's own. A 준비 card shows the picture of its 연구. A construction card shows the 보수 card's.
constexpr int work_research_pictures[work_all_cards]{0x5CE, 0x5CF, 0x5C9, 0x5CE, 0x5CF,
                                                     0x5CA, 0x5CA, 0x5CA, 0x5CA, 0x5CA};
bool is_construction_card(int index) { return index >= work_research_cards; }
constexpr int work_technique_card = 2; // the one card without 「목표 선택」
void write_work_forecast(void *parts, std::wstring_view forecast); // below

// A string of the game's message table, read the way the game's own code does (1E99249).
const wchar_t *work_message(int id) {
  auto *table = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2C643A0), 0);
  if (!table || native_field<std::uint8_t>(table, 0xC) != 1 || native_field<std::uint8_t>(table, 0x14) != 0)
    return L"";
  const auto base = native_field<std::uint32_t>(table, 0x10);
  const auto width = native_field<std::uint16_t>(table, 0xA);
  return reinterpret_cast<const wchar_t *>(table + base +
                                           native_field<std::uint32_t>(table, base + std::size_t{width} * id));
}

void *work_research_window = nullptr; // the window the cards below belong to
bool work_research_governor = false;  // and it is the governor's work-order window
bool work_research_describing = false; // the window is being built: the mod's first answer for its cards
int work_research_pending = -1;        // the card whose 「선택」 opened the list of officers that is up now
bool work_research_listing = false;     // and that list is still up, with the title the mod gave it
void *work_research_card[work_all_cards]{};
bool work_research_applied[work_all_cards]{}; // as the mod last answered (SetWorkResearchCard)
// The game's works are kinds 1..5 (the officer's +350 holds the one applied to); our cards' 「지원」 buttons
// carry 6..15, which the game's code leaves alone wherever it checks the range.
constexpr std::uint8_t work_research_kind = 6;
// Research rides on the game's 기술 work: an officer who applied to a research card has applied to 기술 as far
// as the game knows (officer +350), so the governor's assignment and everything after it are the game's own.
// Research needs the city's 기술 at its cap, where the 기술 work itself has nothing left to do. 건설 임무도 같은
// 기술 임무에 얹힌다(분기 임무가 확정되면 모드가 지운다: 도시 기술은 오르지 않는다).
constexpr std::uint8_t work_research_duty = 3;

// Called from the slot builder's one hook (native_menu_controls) for this window's 31 slots.
void work_window_slots(void *pane, const void *slots, void *owner) {
  std::byte extended[(work_game_slots + work_all_cards) * work_slot_size];
  std::memcpy(extended, slots, work_game_slots * work_slot_size);
  for (int card = 0; card < work_all_cards; ++card)
    std::memcpy(extended + (work_game_slots + card) * work_slot_size,
                static_cast<const std::byte *>(slots) + (work_copied_slot + work_card_column[card]) * work_slot_size,
                work_slot_size);
  s8_build_menu_controls(pane, extended, work_game_slots + work_all_cards, owner);
}

// A research card under a governing player carries one more button, 「목표 선택」, in the gap between the
// candidates' names and the line above the forecast. Its slot is a copy of the 「선택」 button's (0x22), moved
// up and made thinner; the card's own build (1E955F0) hands its 39 slots to the slot builder, whose hook asks here.
constexpr int work_card_slots = 0x27, work_apply_slot = 0x22, work_target_rise = 141, work_target_height = 36;
bool work_target_slot_wanted = false;
NativeMenuControl work_target_control{};
void *work_target_button[5]{}; // the research cards' 「목표 선택」, shown and hidden with their cards

bool work_card_slot_list(void *group, const NativeMenuControl *controls, void *owner) {
  if (!work_target_slot_wanted)
    return false;
  std::array<NativeMenuControl, work_card_slots + 1> extended;
  std::copy_n(controls, work_card_slots, extended.begin());
  auto &target = extended[work_card_slots] = controls[work_apply_slot];
  target.y -= work_target_rise;
  target.height = work_target_height;
  work_target_control = target;
  s8_build_menu_controls(group, extended.data(), work_card_slots + 1, owner);
  return true;
}

// The button is made as 1E98079..1E98154 makes the card's 「선택」 (a CtrlToggleButton: 0x1E8 bytes, base
// constructor E8E00, table 25B63C0, 16945C0 with its place, then onto its slot). Pressing it asks the mod for
// the card's targets (action 4).
void add_work_target_button(void *card, int index) {
  const auto module = native_ui_module;
  auto *button = reinterpret_cast<void *(*)(std::size_t)>(module + 0xEE70)(0x1E8);
  if (!button)
    return;
  std::memset(button, 0, 0x1E8);
  reinterpret_cast<void *(*)(void *)>(module + 0xE8E00)(button);
  native_field<std::uintptr_t>(button, 0) = module + 0x25B63C0;
  const auto &place = work_target_control;
  reinterpret_cast<void (*)(void *, int, int, int, int, void *)>(module + 0x16945C0)(
      button, place.x, place.y, place.width, place.height, card);
  auto *parts = reinterpret_cast<std::byte *>(card) + 0x140;
  reinterpret_cast<void (*)(void *, int, void *, int, int, int)>(module + 0x1D16AA0)(parts, work_card_slots, button,
                                                                                    0x14, 1, 0);
  reinterpret_cast<void (*)(void *, int)>(module + 0x1D15610)(parts, work_card_slots);
  native_field<int>(button, 0x8C) = 1;
  native_field<int>(button, 0x88) = work_research_kind + index;
  work_target_button[index] = button;
  reinterpret_cast<void (*)(void *, const wchar_t *)>(native_field<std::uintptr_t *>(button, 0)[0x298 / 8])(
      button, L"목표 선택");
  // The mod answers with a dialog of its own, so the press opens a session as a menu's does (dispatch_menu_action).
  std::function<void(void *)> clicked = [index](void *) {
    if (!work_research_window || !work_research_governor || native_ui_active.load(std::memory_order_acquire))
      return;
    {
      std::lock_guard lock(native_ui_mutex);
      if (!native_ui_publication.ready)
        return;
      native_ui_session.source = native_ui_publication;
    }
    native_ui_active.store(true, std::memory_order_release);
    dispatch_mod_event(Event::WorkResearchRequested, 4 | (index << 8));
    if (native_ui_session.frames.empty())
      native_ui_active.store(false, std::memory_order_release);
  };
  reinterpret_cast<void (*)(void *, int, void *)>(module + 0xEF40)(button, 0x7FFFFFFE, &clicked);
}

void show_work_card(void *card, bool visible) {
  reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(card, 0)[0x108 / 8])(card, visible);
}

// A card as the game builds its own (1E9D8AB..1E9D952), then renamed. Kind 3 is the 기술 card: 지력 and 발명.
// A construction card is dressed as the 개간 card (kind 1): its 영향능력 is 정치.
void *make_work_research_card(void *window, int index, bool governor) {
  auto *manager = reinterpret_cast<void *(*)()>(native_ui_module + 0x14ED0)();
  auto *heap = native_field<void *>(manager, 0x118);
  std::uint64_t tag[2]{0x35, 0};
  auto *card = reinterpret_cast<void *(*)(void *, std::size_t, void *)>(
      native_field<std::uintptr_t *>(heap, 0)[0x28 / 8])(heap, work_card_size, tag);
  if (!card)
    return nullptr;
  reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x1E98C90)(card);
  const bool choose_target = governor && index != work_technique_card && !is_construction_card(index);
  work_target_slot_wanted = choose_target;
  reinterpret_cast<void (*)(void *, int, int, void *)>(native_ui_module + 0x1E955F0)(card, work_card_x[index],
                                                                                    work_card_y, window);
  work_target_slot_wanted = false;
  reinterpret_cast<void (*)(void *, int, void *, int, int)>(native_ui_module + 0x1D16AA0)(
      reinterpret_cast<std::byte *>(window) + 0x140, work_game_slots + index, card, 0x14, 1);
  reinterpret_cast<void (*)(void *, std::uint8_t)>(native_ui_module + 0x1E92560)(card,
                                                                              is_construction_card(index) ? 1 : 3);
  if (!governor) // the support window's own step for its cards (1E99238); the work-order window has none
    reinterpret_cast<void (*)(void *)>(native_ui_module + 0x1E91AF0)(card);
  auto *parts = reinterpret_cast<std::byte *>(card) + 0x140;
  reinterpret_cast<void (*)(void *, int, const wchar_t *, int)>(native_ui_module + 0x1D17190)(
      parts, 3, work_research_titles[index], 1);
  reinterpret_cast<void (*)(void *, int, int, void *, int, int, bool)>(native_ui_module + 0x1D17640)(
      parts, 9, work_research_pictures[index], card, 1, 0, true);
  // 「지원」 as 1E992A4 labels the game's cards, 「선택」 as 1E9F7AD does in the work-order window.
  if (auto *apply = native_field<void *>(card, 0x1A0))
    reinterpret_cast<void (*)(void *, const wchar_t *)>(native_field<std::uintptr_t *>(apply, 0)[0x298 / 8])(
        apply, work_message(governor ? 0x1A : 0x355));
  // From here on the card answers as kind 6..15: that is what it hands to the 「지원」 callback (card +258).
  native_field<std::uint8_t>(card, 0x220) = static_cast<std::uint8_t>(work_research_kind + index);
  if (auto *apply = native_field<void *>(card, 0x1A0))
    native_field<int>(apply, 0x88) = work_research_kind + index;
  if (choose_target)
    add_work_target_button(card, index);
  show_work_card(card, false);
  return card;
}

// vf 0x2E0 of the window (1E9AAD0): the state hands over the std::function a card calls when its 「지원」 is
// pressed, and the game copies it into its five 임무 cards (+258) with 10830 (copy assignment). Ours get
// the same copy.
void native_work_callback(void *window, void *function) {
  if (window == work_research_window && function)
    for (void *card : work_research_card)
      if (card)
        reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x10830)(
            reinterpret_cast<std::byte *>(card) + 0x258, function);
  reinterpret_cast<void (*)(void *, void *)>(work_callback_hook.original)(window, function);
}

std::uint16_t work_researchers[work_all_cards][4]{}; // as the mod last answered, per card

void *work_officer(std::uint16_t id) {
  void *world = native_field<void *>(reinterpret_cast<void *>(native_ui_module), 0x2E98BC8);
  return world && id && id <= 5200 ? native_field<void *>(world, 0x21BDF0 + id * sizeof(void *)) : nullptr;
}

// The game's settings (685840 gives them, built once from the game's parameters) hold how many officers a city
// may order in a quarter at +3B38 (default 10). Everything that counts orders reads it there: the work-order
// window (1E9EFC0 greys 「결정」 past it, 1E9EBDF), the computer governor (1452461) and the rest (1357342,
// 1E89E26, 1EA0883).
constexpr int original_work_order_limit = 10;
constexpr int work_order_limit = 12;

int &work_order_limit_field() {
  auto *settings = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x685840)();
  return native_field<int>(settings, 0x3B38);
}

void raise_work_order_limit() {
  int &limit = work_order_limit_field();
  // 통합치트는 최초 적용 때 원작 값 10을 검사한다. 게임 도중에 켜도 되도록 시간 제한 없이 기다린다.
  if (limit == original_work_order_limit && overlay_cheat_present())
    return;
  if (limit < work_order_limit)
    limit = work_order_limit;
}

// 1452380(?, city, 0): the computer governor hands out the quarter's works (officer +351) by ability, whatever
// was applied for (+350). The other path of WorkGovernerDecideCompState (1E8E590) gives everyone what they
// applied for. Either way a researcher ends with 기술, the work research rides on.
int work_city_number(void *city); // below

std::uintptr_t native_work_assign(void *self, void *city, std::uintptr_t flag) {
  raise_work_order_limit();
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, void *, std::uintptr_t)>(
      work_assign_hook.original)(self, city, flag);
  // The mod deals the works again by its own order (action 9, the city in the officer's place).
  if (const int number = work_city_number(city))
    dispatch_mod_event(Event::WorkResearchRequested, 9 | (number << 16));
  for (const auto &card : work_researchers)
    for (std::uint16_t id : card)
      if (void *officer = work_officer(id); officer && native_field<std::uint8_t>(officer, 0x350) == work_research_duty)
        native_field<std::uint8_t>(officer, 0x351) = work_research_duty;
  return result;
}

// 얼굴을 그리느라 주인공을 잠시 숨긴 동안에는 세션 검사를 건너뛴다.
std::mutex work_faces_mutex;

// 1E90D90 skips the player's officer (the game object 2E98BC8 holds it at +E0): the game's 임무 cards never
// carry the player. A research card does when the player joined it, so the player is hidden only for the fill.
void draw_work_faces(void *card, void *list) {
  std::lock_guard lock(work_faces_mutex);
  auto *game = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  void *player = game ? native_field<void *>(game, 0xE0) : nullptr;
  if (player)
    native_field<void *>(game, 0xE0) = nullptr;
  reinterpret_cast<void (*)(void *, void *, bool)>(native_ui_module + 0x1E90D90)(card, list, true);
  if (player)
    native_field<void *>(game, 0xE0) = player;
}

// 후보무장: the game's own fill (1E90D90(card, list, 임무 card)) puts the faces and names of a list of
// officers on a card and silhouettes on the rest. The list is the game's pooled list: 10AF0 makes one (+8 points
// at its number), 11050(pool 34C8620, number, at the end) gives a node whose first word is the officer, 152F0
// frees it. This is what the window's 1E98DF0 does for the five 임무 cards.
void fill_work_candidates(void *card, const std::uint16_t *officers, std::size_t count) {
  alignas(8) std::byte list[0x10]{};
  reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x10AF0)(list);
  const auto *number = native_field<std::uint32_t *>(list, 8);
  for (std::size_t index = 0; index < count; ++index) {
    void *officer = work_officer(officers[index]);
    if (!officer)
      continue;
    // Under a governing player the first answer names the officers who applied by themselves (제안, +350) and
    // the player's orders (임명, +351) start from that; later answers name whom the player ordered.
    if (!work_research_governor || work_research_describing)
      native_field<std::uint8_t>(officer, 0x350) = work_research_duty;
    if (work_research_governor)
      native_field<std::uint8_t>(officer, 0x351) = work_research_duty;
    if (auto **node = reinterpret_cast<void **(*)(void *, std::uint32_t, bool)>(native_ui_module + 0x11050)(
            reinterpret_cast<void *>(native_ui_module + 0x34C8620), number ? *number : 0x14000, true))
      *node = officer;
  }
  draw_work_faces(card, list);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x152F0)(list);
}

// 풍운 연구는 게임의 기술 임무와 떨어져 있다. 임무 창 안에서만 연구자가 기술(3)로 지원·배정되고(목록과 인원
// 세기가 게임 것이다), 분기 임무가 확정되면 모드가 연구자의 분기 임무(+F8)를 0 으로 지운다(action 10). 그래서
// 달마다의 임무 실행(1443FF0)이 그들을 건너뛰고 도시 기술은 오르지 않는다. 분기 평가(1C80A90)는 임무가 있는
// 장수의 임무실적(+FA)만 공적으로 바꾸므로, 그동안만 기술로 되돌린다(action 11, 끝나면 12).
// 주인공의 연구는 공방의 「연구」 단추로 게임의 기술 실행 화면에 들어간다. 들어가기 전에 모드가 주인공과 같은
// 연구 장수를 기술로 되돌리고(action 13, 연계와 임무실적이 게임 것이다), 화면이 닫히면 다시 지운다(action 14).
// 그 실행만 연구다: 제목·막대·결과가 연구의 것이고 도시 기술은 오르지 않는다. 「기술」 단추는 게임 그대로다.
std::wstring work_research_command; // 주인공이 이번 분기에 맡은 연구의 이름. 비면 맡은 연구가 없다
std::vector<std::byte> work_research_picture; // the execution window's title while it is a research
std::int32_t work_research_points = 0, work_research_goal = 1, work_research_gain = 0, work_research_record = 0,
             work_research_link = 0;
bool work_research_caption = false; // our title is on the execution window
bool work_research_run = false;     // the protagonist's research is being run right now
bool work_research_linked = false;  // and a 연계 came off in it
bool work_research_button = false;  // 풍운이 켜져 있다: 공방에 「연구」 단추를 둔다
bool work_research_launch = false;  // the 기술 run now on was entered through 「연구」
bool work_exec_open = false;        // an execution window is up (15B6760 filled it, 1841030 not yet)

// 구주의 번영 「건설」도 같은 기술 실행을 빌린다(city_facility_sites.inl). 그 실행 동안 위 연구 값 자리에 건설 값을
// 넣고, 연구 값은 research_saved 에 두었다가 실행이 끝나면 되돌린다.
struct WorkResearchCommandValues {
  std::wstring label;
  std::vector<std::byte> picture;
  std::int32_t points = 0, goal = 1, gain = 0, record = 0, link = 0;
};
bool construction_running = false; // the 기술 run now on is a construction
bool work_research_launch_closing = false; // the window closed inside the run: the launch ends with the run
WorkResearchCommandValues research_saved;

WorkResearchCommandValues read_work_command(const WorkResearchCommand &command) {
  const auto *picture = static_cast<const std::byte *>(command.picture);
  return {command.label, {picture, picture + command.picture_bytes}, command.points, command.goal, command.gain,
          command.record, command.link};
}

WorkResearchCommandValues current_work_command() {
  return {work_research_command, work_research_picture, work_research_points, work_research_goal, work_research_gain,
          work_research_record, work_research_link};
}

void apply_work_command(const WorkResearchCommandValues &values) {
  work_research_command = values.label;
  work_research_picture = values.picture;
  work_research_points = values.points;
  work_research_goal = values.goal;
  work_research_gain = values.gain;
  work_research_record = values.record;
  work_research_link = values.link;
}

void *work_protagonist() {
  void *world = native_field<void *>(reinterpret_cast<void *>(native_ui_module), 0x2E98BC8);
  return world ? native_field<void *>(world, 0xE0) : nullptr;
}

// In the work phase the protagonist has applied for 기술 (+350), and the mod says that 기술 is a research.
bool work_research_held() {
  void *protagonist = work_protagonist();
  return protagonist && !work_research_command.empty() &&
         native_field<std::uint8_t>(protagonist, 0x350) == work_research_duty;
}

// The 기술 run now on is the protagonist's research.
bool work_research_running() { return work_research_launch && !work_research_command.empty(); }

// The run category (15B6760 takes 1 개간, 0xB 상업, 0x15·0x1F, 0x29 기술; the forecast 1798550 gets the command's
// own number, 17859D0 maps it to a value) and the execution window's work number (17983F0, 1..5, 기술 5) that the
// borrowed run is. 「건설」 opens the domestic run of the facility it is pressed in (the command list passes only
// the command number, and the facility's state picks the run), so for a construction every run counts: in the
// farm the forecast came with a category other than 1 and 개발 rose.
bool work_borrowed_category(int category) { return construction_running ? category != 0 : category == 0x29; }

bool work_borrowed_kind(int kind) { return construction_running ? kind >= 1 && kind <= 5 : kind == 5; }

// 175DBD0 and 17983F0 give a work's name (1..5) to the dialogue lines and to the execution window.
const wchar_t *native_work_name(std::uint8_t kind) {
  // The list a research card opened is 기술's own: there the work reads 「연구」(건설 카드면 「건설」).
  if (kind == work_research_duty && work_research_listing)
    return is_construction_card(work_research_pending) ? L"건설" : L"연구";
  // 175DBD0 numbers the works 1..5 with 기술 3; a construction borrows whichever the facility runs.
  if ((kind == work_research_duty && (work_research_held() || work_research_running())) ||
      (construction_running && work_research_running() && kind >= 1 && kind <= 5))
    return work_research_command.c_str();
  return reinterpret_cast<const wchar_t *(*)(std::uint8_t)>(work_name_hook.original)(kind);
}

// A builder or a researcher holds 기술 until the quarter is committed: where an officer's work is written by
// officer, his reads 「건설」 or 「연구」. 1AE4E50 writes the order (+351, else 단련 +352) for the 임무결정 table
// and the lists of officers, 1AE5260 the committed work (+F8).
// 모드가 직접 정한 이름표(SetWorkDutyLabel): 분기 평가 때 기술로 되돌린 연구·건설 장수. 임무 창을 열지 않았거나
// 평가 직전 완공으로 카드에서 빠진 장수도 제 이름표가 나오게 한다. 1 「연구」, 2 「건설」.
std::unordered_map<std::uint16_t, std::uint8_t> work_duty_labels;

const wchar_t *work_duty_name(void *officer, std::size_t offset) {
  if (!officer || native_field<std::uint8_t>(officer, offset) != work_research_duty)
    return nullptr;
  const auto id = native_field<std::uint16_t>(officer, 8);
  if (const auto label = work_duty_labels.find(id); label != work_duty_labels.end())
    return label->second == 2 ? L"건설" : L"연구";
  for (int card = 0; id && card < work_all_cards; ++card)
    if (std::find(std::begin(work_researchers[card]), std::end(work_researchers[card]), id) !=
        std::end(work_researchers[card]))
      return is_construction_card(card) ? L"건설" : L"연구";
  return nullptr;
}

const wchar_t *native_officer_order_name(void *officer) {
  if (const wchar_t *name = work_duty_name(officer, 0x351))
    return name;
  return reinterpret_cast<const wchar_t *(*)(void *)>(officer_order_name_hook.original)(officer);
}

const wchar_t *native_officer_work_name(void *officer) {
  if (const wchar_t *name = work_duty_name(officer, 0xF8))
    return name;
  return reinterpret_cast<const wchar_t *(*)(void *)>(officer_work_name_hook.original)(officer);
}

void sync_city_spare_for_run(); // city_facility_sites.inl

// 17983F0 numbers the works its own way: 기술 is 5 (15B6760 maps category 0x29 to it).
const wchar_t *native_work_exec_name(std::uint8_t kind) {
  if (work_borrowed_kind(kind) && work_research_running())
    return work_research_command.c_str();
  return reinterpret_cast<const wchar_t *(*)(std::uint8_t)>(work_exec_name_hook.original)(kind);
}

// 15B6760(window, officer, category) fills the execution window's left pane: parts at +140 (slot 7 the value
// now, slot 5 the forecast with its colour), the gauge at +1B0 (162EAC0 now, 162BE40 forecast). For a research
// those show its points instead of the city's 기술.
void native_work_exec_person(void *window, void *officer, std::uint8_t category) {
  reinterpret_cast<void (*)(void *, void *, std::uint8_t)>(work_exec_person_hook.original)(window, officer, category);
  if (!std::exchange(work_exec_open, true) && construction_running)
    sync_city_spare_for_run(); // 「건설」 실행 창이 떴다: 빈 판을 숨긴다
  if (!work_borrowed_category(category) || !window || officer != work_protagonist() || !work_research_running())
    return;
  auto *parts = static_cast<std::byte *>(window) + 0x140;
  const auto write = reinterpret_cast<void (*)(void *, int, const wchar_t *, int)>(native_ui_module + 0x1D17190);
  const int goal = std::max(work_research_goal, 1);
  const int after = work_research_points + work_research_gain;
  write(parts, 7, std::to_wstring(work_research_points).c_str(), 1);
  write(parts, 5, (std::to_wstring(after) + L"(+" + std::to_wstring(work_research_gain) + L")").c_str(), 1);
  reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x1D17280)(parts, 5, work_research_gain > 0 ? 7 : 1);
  if (auto *gauge = native_field<void *>(window, 0x1B0)) {
    reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x162EAC0)(gauge, work_research_points, goal);
    reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x162BE40)(gauge, std::min(after, goal), goal);
  }
  if (!work_research_picture.empty())
    work_research_caption =
        set_header_caption(work_research_picture.data(), work_research_picture.size(), false) || work_research_caption;
}

// The research run is over (or never opened): the mod takes the researchers off 기술 again (action 14).
void end_work_research_launch() {
  if (!std::exchange(work_research_launch, false))
    return;
  if (std::exchange(construction_running, false)) { // 건설 실행이 끝났다(action 18): 연구 값을 되돌린다
    apply_work_command(research_saved);
    dispatch_mod_event(Event::WorkResearchRequested, 18);
    return;
  }
  dispatch_mod_event(Event::WorkResearchRequested, 14);
}

// 1841030: CityStateDomesticAffairs ends (run or cancelled). The title goes back to the game's.
std::uintptr_t native_work_exec_exit(void *state, void *b, void *c, void *d) {
  if (std::exchange(work_research_caption, false))
    set_header_caption(nullptr, 0, false);
  work_exec_open = false;
  if (construction_running)
    sync_city_spare_for_run(); // 실행 창이 닫혔다: 숨겨 둔 빈 판을 되살린다
  // 결정을 누르면 실행(17A8B10)이 이 화면을 닫고 나서 값을 매긴다: 그 안에서는 아직 빌린 실행이므로 실행이 끝날 때
  // (end_work_research_run) 마친다. 취소로 닫히면 바로 마친다.
  if (work_research_run)
    work_research_launch_closing = true;
  else
    end_work_research_launch();
  return reinterpret_cast<std::uintptr_t (*)(void *, void *, void *, void *)>(work_exec_exit_hook.original)(state, b, c,
                                                                                                          d);
}

// The run (17A8B10) adds what it raised the city's value by to the officer's 임무실적: three words at +FA,
// one per month of the quarter, their sum against the target (16F5A40). A research raises nothing there, so
// its share is put in just before the run. 공적 follows from that sum at the quarter's evaluation (1C80A90).
void add_work_research_record(void *officer, int category) {
  if (!work_borrowed_category(category) || officer != work_protagonist() || !work_research_running())
    return;
  work_research_run = true;
  if (work_research_record <= 0)
    return;
  void *world = native_field<void *>(reinterpret_cast<void *>(native_ui_module), 0x2E98BC8);
  const int month = (native_field<std::uint32_t>(world, 0x72D0) >> 16) & 0xFF;
  if (month < 1)
    return;
  auto &record = native_field<std::int16_t>(officer, 0xFA + ((month - 1) % 3) * sizeof(std::int16_t));
  record = static_cast<std::int16_t>(std::min(record + work_research_record, 30000));
}

bool work_research_assigned() { return !work_research_command.empty(); }

// The protagonist's quarter work is 0 while he researches, so the game's marks of his work (the facility icon's
// 임무 badge and rate, the command's mark) would be gone. Where they are drawn he is shown as holding 기술.
template <class Draw> auto as_researcher(Draw draw) {
  void *protagonist = work_protagonist();
  if (!protagonist || !work_research_assigned() || native_field<std::uint8_t>(protagonist, 0xF8) != 0)
    return draw();
  native_field<std::uint8_t>(protagonist, 0xF8) = work_research_duty;
  const auto result = draw();
  native_field<std::uint8_t>(protagonist, 0xF8) = 0;
  return result;
}

// 1796340(officer, facility): whether the facility is where the officer's quarter work is done (기술 is 공방 6).
// The facility icon (1600540) asks it for the protagonist before it shows his badge.
bool native_work_facility(void *officer, std::uint8_t facility) {
  const auto original = reinterpret_cast<bool (*)(void *, std::uint8_t)>(work_facility_hook.original);
  if (officer != work_protagonist())
    return original(officer, facility);
  return as_researcher([&] { return original(officer, facility); });
}

// 17963C0(officer): the quarter work's 달성률 from 임무실적, 0 without a work. The icon shows it under the badge.
std::uint32_t native_work_rate(void *officer) {
  const auto original = reinterpret_cast<std::uint32_t (*)(void *)>(work_rate_hook.original);
  if (officer != work_protagonist())
    return original(officer);
  return as_researcher([&] { return original(officer); });
}

// 「연구」 is labelled by the game's own function as the 기술 command it runs (1607CEB passes 53 and command 0,
// which it takes from the number): the costs and, with the protagonist shown as holding 기술, the mark of his
// work. Then it gets its own number, name and state back.
void label_work_research_button(void *button) {
  if (!work_research_assigned())
    return;
  as_researcher([&] {
    reinterpret_cast<void (*)(void *, void *, std::uint16_t, const wchar_t *, std::uint8_t)>(
        facility_command_label_hook.original)(button, workshop_label_context, 0x53, L"연구", 0);
    return 0;
  });
  native_field<std::uint16_t>(button, 0x288) = work_research_button_id;
  auto *vtable = native_field<std::uintptr_t *>(button, 0);
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x110 / 8])(button, true);
  reinterpret_cast<void (*)(void *, bool)>(vtable[0x108 / 8])(button, true);
}

// The 「연구」 button in the workshop's command list (+1A0, eight buttons) once its builder has run, or null.
void *work_research_button_in(void *menu) {
  for (int slot = 0; menu && slot < 8; ++slot)
    if (void *button = native_field<void *>(menu, 0x1A0 + slot * sizeof(void *));
        button && native_field<std::uint16_t>(button, 0x288) == work_research_button_id)
      return button;
  return nullptr;
}

// Called every frame for a facility's command layout (class 25E5250; +294 facility, 6 = 공방; +1D8 its command
// list). 분기 임무가 정해져 연구 이름이 들어오는 시점은 명령 목록을 만든 뒤다.
// 「연구」 단추는 주인공이 연구를 맡았고 야간 내정 제한이 없을 때만 활성화한다.
void refresh_work_research_command(void *layout) {
  if (!work_research_button || native_field<std::uintptr_t>(layout, 0) != native_ui_module + 0x25E5250 ||
      native_field<std::uint8_t>(layout, 0x294) != 6)
    return;
  void *button = work_research_button_in(native_field<void *>(layout, 0x1D8));
  if (!button)
    return;
  const bool enabled = work_research_assigned() && !night_blocked_command_reason(work_research_button_id);
  if (((native_field<std::uint32_t>(button, 0x40) & 4) != 0) != enabled) {
    auto *vtable = native_field<std::uintptr_t *>(button, 0);
    reinterpret_cast<void (*)(void *, bool)>(vtable[0x110 / 8])(button, enabled);
  }
}

// A facility command was pressed. A 「연구」 run that never opened its window is given up first.
void work_command_pressed() {
  if (work_research_launch && !work_exec_open)
    end_work_research_launch();
}

// 「연구」 pressed: the run is the game's 기술 run, entered through the 기술 button (id 53) of the same list. The
// game greys 기술 while the city's 기술 is at its cap, so it is let through for this one press.
void launch_work_research(void *callback, void (*original)(void *, void **)) {
  void *menu = native_field<void *>(callback, 8);
  void *technology = nullptr;
  for (int slot = 0; menu && slot < 8 && !technology; ++slot)
    if (void *button = native_field<void *>(menu, 0x1A0 + slot * sizeof(void *));
        button && native_field<std::uint16_t>(button, 0x288) == 0x53)
      technology = button;
  if (!technology || !work_research_assigned())
    return;
  work_research_launch = true;
  dispatch_mod_event(Event::WorkResearchRequested, 13);
  auto &flags = native_field<std::uint32_t>(technology, 0x40);
  const auto saved = flags;
  flags |= 4;
  void *argument = technology;
  original(callback, &argument);
  flags = saved;
}

// The mod hears of a 연계 (action 3) and that the run was a research (action 15) before
// DomesticActivityCompleted, which follows this.
void end_work_research_run() {
  const bool ran = work_research_run, linked = ran && work_research_linked;
  work_research_run = work_research_linked = false;
  // 건설 실행이면 연계 19, 실행 17 로 알린다(연구의 3·15 와 섞이지 않게).
  if (linked)
    dispatch_mod_event(Event::WorkResearchRequested, construction_running ? 19 : 3);
  if (ran)
    dispatch_mod_event(Event::WorkResearchRequested, construction_running ? 17 : 15);
  if (std::exchange(work_research_launch_closing, false))
    end_work_research_launch();
}

// 1798550(city, category, officer, partner, ...): the value a run will reach. The run (17A8B10) calls it with
// the officer whose 연계 came off, or none. A research run raises research, not the city's 기술: it reaches the
// value the city has now (179CF30).
// 1798550 is hooked once, by domestic_gain_services.inl (a second hook on it does not install); its hook asks
// here after the original has run. Returns the value to answer instead, or nothing.
std::optional<std::uint32_t> work_forecast_override(void *city, std::uint8_t category, void *partner) {
  if (work_research_run && work_borrowed_category(category))
    work_research_linked = partner != nullptr;
  if (!work_borrowed_category(category) || !city || !work_research_running())
    return std::nullopt;
  // 부른 쪽(17A9A84)은 결과가 지금 값과 같고 상한(179CFB0) 아래면 1 을 더해 준다(최소 +1). 지금 값보다 하나 작게
  // 답하면 오른 양이 0 이하가 되어 0 으로 잘린다(17A9AC0).
  return reinterpret_cast<std::uint32_t (*)(void *, std::uint32_t)>(native_ui_module + 0x179CF30)(city, category) - 1;
}

// 15B3620(panel, officer, partner, ?, category) fills one 연계후보 row; slot 0xE of its parts (+140) is what the
// partner would add to the city's value, 0 for a research.
void native_work_coop(void *panel, void *officer, void *partner, void *d, std::uint8_t category) {
  reinterpret_cast<void (*)(void *, void *, void *, void *, std::uint8_t)>(work_coop_hook.original)(panel, officer,
                                                                                                 partner, d, category);
  if (!work_borrowed_category(category) || !panel || !partner || officer != work_protagonist() ||
      !work_research_running())
    return;
  reinterpret_cast<void (*)(void *, int, const wchar_t *, int)>(native_ui_module + 0x1D17190)(
      static_cast<std::byte *>(panel) + 0x140, 0xE, (L"+" + std::to_wstring(work_research_link)).c_str(), 1);
}

// 1726190(city): WorkUpdateDataState (1E8AD64) makes the quarter's works each officer's +F8 (from +351 when it
// is 1..5). Then the mod takes the city's researchers off 기술 (action 10, the city in the officer's place).
// All four arguments go through: the original may read more than the city.
std::uintptr_t native_work_commit(void *city, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      work_commit_hook.original)(city, b, c, d);
  if (const int number = work_city_number(city))
    dispatch_mod_event(Event::WorkResearchRequested, 10 | (number << 16));
  return result;
}

// 1C80A90(city) (called at 1BD3A3C): the quarter's evaluation. An officer whose +F8 is 0 is passed over
// (1C80E2D); the others get 공적 from their 임무실적 (1759CA0, reasons 55..58). The researchers hold 기술 for it.
std::uintptr_t native_work_evaluate(void *city, std::uintptr_t b, std::uintptr_t c, std::uintptr_t d) {
  const int number = work_city_number(city);
  if (number)
    dispatch_mod_event(Event::WorkResearchRequested, 11 | (number << 16));
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      work_evaluate_hook.original)(city, b, c, d);
  if (number)
    dispatch_mod_event(Event::WorkResearchRequested, 12 | (number << 16));
  return result;
}

// 138D6B0(effect, values): the run's 「결과 +n」 takes its values here: byte +0 the work as 17983F0 numbers it
// (기술 5), dword +4 what the city's value rose by, 0x14 bytes in all. A research shows its own gain.
void native_work_result(void *effect, const void *values) {
  const auto original = reinterpret_cast<void (*)(void *, const void *)>(work_result_hook.original);
  if (!work_research_run || !values || !work_borrowed_kind(*static_cast<const std::uint8_t *>(values))) {
    original(effect, values);
    return;
  }
  std::byte own[0x14];
  std::memcpy(own, values, sizeof(own));
  const std::int32_t gain = work_research_gain + (work_research_linked ? work_research_link : 0);
  std::memcpy(own + 4, &gain, sizeof(gain));
  original(effect, own);
}

// The mod deals the city's works itself (TitleWorkPlan): what it needs to weigh them, and the orders it gives.
// 17A7D30(officer, work 1..5): one run's gain; the card's 달성예측 (1E909F0) counts three runs per officer.
// The cards' second line (1E904A0) works the balances out with the gain still to come:
// 군량 = 17A71B0(city, 개발 + gain, 치안, 1, 0) - 17A52B0(city +C4, city), 금 = 17A74B0(city, 상업 + gain, 1) less
// the salaries (170C350) of the city's officers.
void *work_city(std::uint64_t number) {
  void *world = native_field<void *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  return world && number >= 1 && number <= static_cast<std::uint64_t>(native_max_city_id()) ? native_field<void *>(world, native_city_offset() + number * 8) : nullptr;
}

int work_city_number(void *city) {
  for (std::uint64_t number = 1; number <= static_cast<std::uint64_t>(native_max_city_id()); ++number)
    if (city && work_city(number) == city)
      return static_cast<int>(number);
  return 0;
}

std::vector<void *> work_listed(void *owner, std::size_t offset); // below

// A balance may be below zero, which an operation's answer cannot be (that is a refusal): it goes up by this.
constexpr std::int64_t work_balance_bias = std::int64_t{1} << 32;

// Orders the mod gives while the work-order window is being built wait here: the build hands the window no city
// yet (a card's 달성예측, 1E909F0, reads it at +228), and the refresh with the city that follows (vf 0x298,
// 1E9EB80) puts every order back to what the officers proposed. They are given after that refresh.
std::vector<std::pair<std::uint16_t, std::uint16_t>> work_pending_orders; // officer, work | 단련 << 8

// vf 0x2D0 of the work-order window deals the listed officers to the 임무 cards (third argument 1) and the 단련
// cards (0) by their orders, vf 0x2D8 counts them; the game calls the three in this order after 일괄해제 (1E9EAA9).
void redeal_work_orders(void *window) {
  alignas(8) std::byte list[0x10]{};
  reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x10AF0)(list);
  const auto *number = native_field<std::uint32_t *>(list, 8);
  for (void *officer : work_listed(window, 0x2F0))
    if (auto **node = reinterpret_cast<void **(*)(void *, std::uint32_t, bool)>(native_ui_module + 0x11050)(
            reinterpret_cast<void *>(native_ui_module + 0x34C8620), number ? *number : 0x14000, true))
      *node = officer;
  auto **table = native_field<std::uintptr_t **>(window, 0);
  using Deal = void (*)(void *, void *, int);
  reinterpret_cast<Deal>(table[0x2D0 / 8])(window, list, 1);
  reinterpret_cast<Deal>(table[0x2D0 / 8])(window, list, 0);
  reinterpret_cast<void (*)(void *)>(table[0x2D8 / 8])(window);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x152F0)(list);
}

// 열린 보주 가운데 단련 효과(0x54)가 있는가. 원본은 이것이 없으면 단련 탭을 감추고(1E9E17B) 제안하지 않으며(1E89A96),
// 이미 단련에 넣어 둔 장수도 달마다 건너뛴다(1443D0B). 모든 세력이 같은 값을 본다.
bool work_training_open() {
  auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
  int sum = 0;
  for (std::uint16_t id = 1; root && id < 0x1F5; ++id) {
    auto *jewel = native_field<std::byte *>(root, 0x588EF0 + id * sizeof(void *));
    if (!jewel || !reinterpret_cast<int (*)(std::uint16_t)>(native_ui_module + 0x17ABBF0)(id))
      continue;
    for (const std::size_t effect : {0xE, 0x14, 0x1A})
      if (native_field<std::uint8_t>(jewel, effect) == 0x54)
        sum += native_field<std::uint16_t>(jewel, effect + 4);
  }
  return sum > 0;
}

std::optional<std::int64_t> invoke_work_order_service(Operation operation, std::uint64_t target,
                                                      std::int64_t argument) {
  switch (operation) {
  case Operation::ReadWorkGain: {
    void *officer = work_officer(static_cast<std::uint16_t>(target));
    if (!officer || target > 5200 || argument < 1 || argument > 5)
      return -1;
    return reinterpret_cast<std::int32_t (*)(void *, std::uint8_t)>(native_ui_module + 0x17A7D30)(
        officer, static_cast<std::uint8_t>(argument));
  }
  case Operation::ReadCityWorkBalance: {
    auto *city = static_cast<std::byte *>(work_city(target));
    const int kind = static_cast<int>(argument & 0xFF), gain = static_cast<int>(argument >> 8);
    if (!city || (kind != 1 && kind != 2))
      return 0;
    if (kind == 1) {
      const int income = reinterpret_cast<std::int32_t (*)(void *, std::uint32_t, std::uint32_t, std::uint32_t,
                                                           std::uint32_t)>(native_ui_module + 0x17A71B0)(
          city, native_field<std::uint16_t>(city, 0xCE) + gain, native_field<std::uint8_t>(city, 0xDE), 1, 0);
      const int upkeep = reinterpret_cast<std::int32_t (*)(std::uint32_t, void *)>(native_ui_module + 0x17A52B0)(
          native_field<std::uint32_t>(city, 0xC4), city);
      return work_balance_bias + income - upkeep;
    }
    return work_balance_bias + reinterpret_cast<std::int32_t (*)(void *, std::uint32_t, std::uint32_t)>(
                                   native_ui_module + 0x17A74B0)(city, native_field<std::uint16_t>(city, 0xD2) + gain, 1);
  }
  case Operation::ReadWorkOrderLimit: // argument 1: 단련이 열렸는가
    if (argument == 1)
      return work_training_open();
    raise_work_order_limit();
    return work_order_limit_field();
  case Operation::ReadOfficerSalary: {
    void *officer = target <= 5200 ? work_officer(static_cast<std::uint16_t>(target)) : nullptr;
    return officer ? reinterpret_cast<std::uint16_t (*)(void *)>(native_ui_module + 0x170C350)(officer) : 0;
  }
  case Operation::SetWorkOrder: {
    void *officer = target <= 5200 ? work_officer(static_cast<std::uint16_t>(target)) : nullptr;
    const int work = static_cast<int>(argument & 0xFF), train = static_cast<int>((argument >> 8) & 0xFF);
    if (!officer || work > 5 || train > 5 || (work && train))
      return -1;
    if (work_research_describing && work_research_governor) {
      work_pending_orders.emplace_back(static_cast<std::uint16_t>(target), static_cast<std::uint16_t>(argument));
      return 1;
    }
    native_field<std::uint8_t>(officer, 0x351) = static_cast<std::uint8_t>(work);
    native_field<std::uint8_t>(officer, 0x352) = static_cast<std::uint8_t>(train);
    return 1;
  }
  default:
    return std::nullopt;
  }
}

// SetWorkResearchCard: the mod's answer for one card.
std::optional<std::int64_t> invoke_work_research_service(Operation operation, std::uint64_t target,
                                                         std::int64_t argument, void *data, std::uint32_t bytes) {
  if (const auto answer = invoke_work_order_service(operation, target, argument))
    return answer;
  if (operation == Operation::SetWorkDutyLabel) {
    if (target == 0)
      work_duty_labels.clear();
    else if (target > 0xFFFF || argument < 0 || argument > 2)
      return -1;
    else if (argument == 0)
      work_duty_labels.erase(static_cast<std::uint16_t>(target));
    else
      work_duty_labels[static_cast<std::uint16_t>(target)] = static_cast<std::uint8_t>(argument);
    return 1;
  }
  if (operation == Operation::SetWorkResearchCommand) {
    // target 1: 풍운 is on and the workshop carries the 「연구」 button (greyed while nothing is held).
    work_research_button = target == 1;
    // 건설 실행 중이면 연구 값 자리에 건설 값이 들어 있으므로, 실행 뒤에 되돌릴 연구 값을 고친다.
    if (!bytes) {
      (construction_running ? research_saved.label : work_research_command).clear();
      return 1;
    }
    if (!data || bytes != sizeof(WorkResearchCommand))
      return -1;
    const auto &command = *static_cast<const WorkResearchCommand *>(data);
    if (!command.label || (command.picture_bytes && !command.picture))
      return -1;
    if (construction_running)
      research_saved = read_work_command(command);
    else
      apply_work_command(read_work_command(command));
    return 1;
  }
  if (operation != Operation::SetWorkResearchCard)
    return std::nullopt;
  if (target >= work_all_cards || !data || bytes != sizeof(WorkResearchCard))
    return -1;
  auto *card = work_research_window ? work_research_card[target] : nullptr;
  if (!card)
    return 0;
  const auto &text = *static_cast<const WorkResearchCard *>(data);
  auto *parts = reinterpret_cast<std::byte *>(card) + 0x140;
  const auto write = reinterpret_cast<void (*)(void *, int, const wchar_t *, int)>(native_ui_module + 0x1D17190);
  const auto show = reinterpret_cast<void (*)(void *, int, bool)>(native_ui_module + 0x1D174B0);
  std::copy(std::begin(text.officers), std::end(text.officers), work_researchers[target]);
  fill_work_candidates(card, text.officers, std::size(text.officers)); // first: it redraws the card's lines
  show(parts, 0x20, text.target && *text.target); // the line under 달성예측
  write(parts, 0x20, text.target ? text.target : L"", 1);
  if (text.title)
    write(parts, 3, text.title, 1);
  write_work_forecast(parts, text.forecast ? text.forecast : L"");
  // The head of the card, where the game's cards carry the city's value: points, 「/」, goal (slots 4..6, as
  // 1E91F13 writes them) and the gauge (162EAC0 now, 162BE40 the forecast). A card with no target shows none.
  const bool aimed = text.goal > 1;
  for (int slot = 4; slot <= 6; ++slot)
    show(parts, slot, aimed);
  write(parts, 4, std::to_wstring(text.points).c_str(), 1);
  write(parts, 6, std::to_wstring(text.goal).c_str(), 1);
  if (auto *gauge = native_field<void *>(card, 0x1B8)) {
    reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x162EAC0)(gauge, text.points,
                                                                             std::max(text.goal, 1));
    reinterpret_cast<void (*)(void *, int, int)>(native_ui_module + 0x162BE40)(gauge, text.points,
                                                                             std::max(text.goal, 1));
    reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(gauge, 0)[0x108 / 8])(gauge, aimed);
  }
  work_research_applied[target] = argument != 0;
  if (auto *apply = native_field<void *>(card, 0x1A0))
    reinterpret_cast<void (*)(void *, bool)>(native_field<std::uintptr_t *>(apply, 0)[0x2E8 / 8])(
        apply, argument != 0);
  return 1;
}

// 달성예측 as the game's cards write it (1E90BF0..1E90D37): the gain 「(+n)」 in slot 0x1F, the total in slot 0x1E
// moved right by (7 - the gain's length) * step / 4 + step (1D15070), step 55 or 60 by the language (2C51FB8 or
// 2C59248, picked as 1E90C6C does), and both coloured 7 when there is a gain, 1 when not. The mod's forecast is
// 「total(+gain)」; in one slot it was squeezed to fit.
void write_work_forecast(void *parts, std::wstring_view forecast) {
  const auto module = native_ui_module;
  const auto open = forecast.find(L'(');
  const std::wstring total(forecast.substr(0, open)),
      gain(open == std::wstring_view::npos ? std::wstring_view{} : forecast.substr(open));
  const auto write = reinterpret_cast<void (*)(void *, int, const wchar_t *, int)>(module + 0x1D17190);
  const auto colour = reinterpret_cast<void (*)(void *, int, int)>(module + 0x1D17280);
  const int shade = gain.empty() || gain == L"(+0)" ? 1 : 7;
  write(parts, 0x1F, gain.c_str(), 1);
  colour(parts, 0x1F, shade);
  void *language = native_field<void *>(reinterpret_cast<void *>(module + 0x2E99C98), 0);
  std::uint8_t kind = language ? native_field<std::uint8_t>(language, 0x188) : std::uint8_t{0xFF};
  if (kind == 0xFF)
    kind = reinterpret_cast<std::uint8_t (*)()>(module + 0x16AC280)();
  const int step = native_field<std::int32_t>(reinterpret_cast<void *>(module + (kind == 1 ? 0x2C51FB8 : 0x2C59248)), 0);
  const int x = step / 4 * (7 - static_cast<int>(gain.size())) + step;
  reinterpret_cast<void (*)(void *, int, int, int)>(module + 0x1D15070)(parts, 0x1E, x, 1);
  write(parts, 0x1E, total.c_str(), 1);
  colour(parts, 0x1E, shade);
}

bool work_research_any_applied() {
  return std::any_of(std::begin(work_research_applied), std::end(work_research_applied), [](bool on) { return on; });
}

// 1E9F990(state, kind): the player pressed 「지원」 on a card. state +10 is the window. The game toggles the
// protagonist's +350 between kind and 0 and redraws its five buttons.
void native_work_apply(void *state, std::uint8_t kind) {
  const auto original = reinterpret_cast<void (*)(void *, std::uint8_t)>(work_apply_hook.original);
  if (!state || native_field<void *>(state, 0x10) != work_research_window || !work_research_window) {
    original(state, kind);
    return;
  }
  if (kind < work_research_kind) { // one of the game's works: ours is given up first
    if (work_research_any_applied())
      dispatch_mod_event(Event::WorkResearchRequested, 2);
    original(state, kind);
    return;
  }
  if (kind >= work_research_kind + work_all_cards)
    return;
  dispatch_mod_event(Event::WorkResearchRequested, 1 | ((kind - work_research_kind) << 8));
  auto *root = native_field<std::byte *>(reinterpret_cast<void *>(native_ui_module + 0x2E98BC8), 0);
  auto *protagonist = root ? native_field<std::byte *>(root, 0xE0) : nullptr;
  const auto current = protagonist ? native_field<std::uint8_t>(protagonist, 0x350) : std::uint8_t{0};
  // The game's call sets the work, or clears it when it is already that work.
  if (work_research_any_applied() != (current == work_research_duty))
    original(state, work_research_duty);
}

// vf 0x290 of either window: the game's build, then our cards. Both builds hand their four arguments on to the
// base's (1E9B740 reads edx, r8d and r9 for the layout), so all four go through.
void trim_work_orders(void *window); // below
extern bool work_list_swapped;
void swap_work_list_settings(); // below

std::uintptr_t build_work_research(void *window, std::uintptr_t a, std::uintptr_t b, std::uintptr_t c, void *original,
                                   bool governor) {
  raise_work_order_limit();
  if (work_list_swapped) // a list left without the window's refresh
    swap_work_list_settings();
  work_research_window = nullptr;
  work_research_tab.store(-1, std::memory_order_release);
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      original)(window, a, b, c);
  if (work_research_tab.load(std::memory_order_acquire) < 0 ||
      native_field<int>(window, 0x150) != work_game_slots + work_all_cards)
    return result;
  std::fill(std::begin(work_target_button), std::end(work_target_button), nullptr);
  for (int i = 0; i < work_all_cards; ++i)
    work_research_card[i] = make_work_research_card(window, i, governor);
  std::fill(std::begin(work_research_applied), std::end(work_research_applied), false);
  for (auto &card : work_researchers)
    std::fill(std::begin(card), std::end(card), std::uint16_t{0});
  work_research_window = window;
  work_research_governor = governor;
  work_research_pending = -1;
  work_research_describing = true;
  work_pending_orders.clear();
  dispatch_mod_event(Event::WorkResearchRequested, 0);
  work_research_describing = false;
  if (governor)
    trim_work_orders(window);
  return result;
}

std::uintptr_t native_work_build(void *window, std::uintptr_t a, std::uintptr_t b, std::uintptr_t c) {
  return build_work_research(window, a, b, c, work_build_hook.original, false);
}

std::uintptr_t native_work_decide_build(void *window, std::uintptr_t a, std::uintptr_t b, std::uintptr_t c) {
  return build_work_research(window, a, b, c, work_decide_build_hook.original, true);
}

// vf 0x298 of the work-order window (1E9EB80, the city in rdx): the refresh that follows the build. The orders the
// mod gave while the window was built are given now, and the cards dealt again as after 일괄해제.
std::uintptr_t native_work_reset(void *window, std::uintptr_t a, std::uintptr_t b, std::uintptr_t c) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      work_reset_hook.original)(window, a, b, c);
  if (window != work_research_window || !work_research_governor || work_pending_orders.empty())
    return result;
  for (const auto &[id, order] : std::exchange(work_pending_orders, {}))
    if (void *officer = work_officer(id)) {
      native_field<std::uint8_t>(officer, 0x351) = static_cast<std::uint8_t>(order & 0xFF);
      native_field<std::uint8_t>(officer, 0x352) = static_cast<std::uint8_t>(order >> 8);
    }
  redeal_work_orders(window);
  trim_work_orders(window);
  return result;
}

// vf 0x308 of either window. 「연구」 shows cards 0..4, 「건설」 cards 5..9.
void change_work_tab(void *window, void *button, void *original) {
  const int ours = work_research_tab.load(std::memory_order_acquire);
  const int pressed = button ? native_field<int>(button, 0x88) : -1;
  const bool chosen = ours >= 0 && window == work_research_window && (pressed == ours || pressed == ours + 1);
  const bool building = chosen && pressed == ours + 1;
  if (window == work_research_window)
    for (int index = 0; index < work_all_cards; ++index)
      if (void *card = work_research_card[index]) {
        const bool shown = chosen && is_construction_card(index) == building;
        show_work_card(card, shown);
        if (index < work_research_cards && work_target_button[index])
          show_work_card(work_target_button[index], shown);
      }
  if (!chosen) {
    reinterpret_cast<void (*)(void *, void *)>(original)(window, button);
    return;
  }
  for (std::size_t slot = work_first_card; slot <= work_last_card; slot += sizeof(void *))
    if (auto *card = native_field<void *>(window, slot))
      show_work_card(card, false);
  // The work-order window's line at the top (window +238, its +1A0), which 1E9E8DC writes for the game's tabs.
  if (auto *guide = work_research_governor ? native_field<void *>(window, 0x238) : nullptr)
    if (auto *text = native_field<void *>(guide, 0x1A0))
      reinterpret_cast<void (*)(void *, const wchar_t *)>(native_ui_module + 0x1EF6360)(
          text, building ? L"건설을 맡을 장수를 정해주십시오" : L"연구할 목표를 정해주십시오");
}

void native_work_tab_changed(void *window, void *button) {
  change_work_tab(window, button, work_tab_changed_hook.original);
}

void native_work_decide_tab(void *window, void *button) { change_work_tab(window, button, work_decide_tab_hook.original); }

// The officer list of a work (1EA1820) takes its columns from the game's list settings: 186360() + 1063D8 +
// list kind * 2D0, the kind 15 + work (개간 15 … 기술 17). A construction card opens 기술's list (the work it rides
// on), whose ability column is 지력; while it is up the 기술 and 개간 settings are swapped, so it shows 정치.
constexpr std::size_t work_list_settings = 0x1063D8, work_list_setting_size = 0x2D0;
constexpr int work_farming_list = 0x15, work_technology_list = 0x17;
bool work_list_swapped = false;

void swap_work_list_settings() {
  auto *settings = reinterpret_cast<std::byte *(*)()>(native_ui_module + 0x186360)();
  if (!settings)
    return;
  std::byte *farming = settings + work_list_settings + work_farming_list * work_list_setting_size;
  std::byte *technology = settings + work_list_settings + work_technology_list * work_list_setting_size;
  std::swap_ranges(farming, farming + work_list_setting_size, technology);
  work_list_swapped = !work_list_swapped;
}

// 764BE0(function, &kind): what a card of the work-order window calls when its 「선택」 is pressed. The
// function holds the state's record (+8; its +10 is the window): the game notes the kind there and moves on to
// the list of officers. A research card opens the list of 기술, the work research rides on; whom the player
// orders there is sorted out when the window is drawn again (sync_work_researchers).
void native_work_select(void *function, const std::uint8_t *kind) {
  const auto original = reinterpret_cast<void (*)(void *, const std::uint8_t *)>(work_select_hook.original);
  void *record = function ? native_field<void *>(function, 8) : nullptr;
  if (!kind || !record || !work_research_window || !work_research_governor ||
      native_field<void *>(record, 0x10) != work_research_window || *kind < work_research_kind) {
    original(function, kind);
    return;
  }
  if (*kind >= work_research_kind + work_all_cards)
    return;
  work_research_pending = *kind - work_research_kind;
  // The list is 기술's own, title and all: the mod is told so that it can put the card's title on (action 7),
  // and again when the window is back (action 8, native_work_refresh).
  work_research_listing = true;
  dispatch_mod_event(Event::WorkResearchRequested, 7 | (work_research_pending << 8));
  if (is_construction_card(work_research_pending) && !work_list_swapped)
    swap_work_list_settings();
  original(function, &work_research_duty);
}

// vf 0x2F0 of the window (1E9A8F0): like 1E9AAD0, for the function a card's 돋보기 calls (card +2D8). The
// 돋보기 keeps the kind 기술 (its own copy at +88), so it opens that work's list of candidates as on the game's card.
void native_work_detail_callback(void *window, void *function, std::uintptr_t a, std::uintptr_t b) {
  if (window == work_research_window && work_research_governor && function)
    for (void *card : work_research_card)
      if (card)
        reinterpret_cast<void (*)(void *, void *)>(native_ui_module + 0x10830)(
            reinterpret_cast<std::byte *>(card) + 0x2D8, function);
  reinterpret_cast<void (*)(void *, void *, std::uintptr_t, std::uintptr_t)>(work_detail_callback_hook.original)(
      window, function, a, b);
}

// The officers of a pooled list that the owner names at the offset (the window's +2F0, a card's +238).
std::vector<void *> work_listed(void *owner, std::size_t offset) {
  std::vector<void *> officers;
  auto *index = native_field<std::uint32_t *>(owner, offset);
  auto **lists = native_field<void ***>(reinterpret_cast<void *>(native_ui_module + 0x34C8630), 0);
  if (index && lists && *index < native_field<std::uint32_t>(reinterpret_cast<void *>(native_ui_module + 0x34C8660), 0))
    for (void **node = lists[*index]; node; node = static_cast<void **>(node[1]))
      if (node[0])
        officers.push_back(node[0]);
  return officers;
}

// The officers the window lists (as 1E9EA24 walks them) who are ordered 기술.
std::vector<std::uint16_t> work_ordered_researchers(void *window) {
  std::vector<void *> ordered;
  for (void *officer : work_listed(window, 0x2F0))
    if (native_field<std::uint8_t>(officer, 0x351) == work_research_duty)
      ordered.push_back(officer);
  std::vector<std::uint16_t> ids;
  for (std::uint16_t id = 1; id <= 5200 && ids.size() < ordered.size(); ++id)
    if (std::find(ordered.begin(), ordered.end(), work_officer(id)) != ordered.end())
      ids.push_back(id);
  return ids;
}

bool is_work_researcher(std::uint16_t id) {
  for (const auto &card : work_researchers)
    if (std::find(std::begin(card), std::end(card), id) != std::end(card))
      return true;
  return false;
}

// Research rides on 기술, so the game puts the researchers on the 기술 card of the 임무 tab as well. The card's
// faces are drawn again without them (1E90D90 only draws: the card's own list at +238, which the count and the
// cost at the top are worked out from, stays whole).
void hide_work_researchers(void *window) {
  void *card = native_field<void *>(window, work_first_card + (work_research_duty - 1) * sizeof(void *));
  if (!card)
    return;
  std::vector<void *> researchers, shown;
  for (const auto &cards : work_researchers)
    for (std::uint16_t id : cards)
      if (void *officer = id ? work_officer(id) : nullptr)
        researchers.push_back(officer);
  for (void *officer : work_listed(card, 0x238))
    if (std::find(researchers.begin(), researchers.end(), officer) == researchers.end())
      shown.push_back(officer);
  alignas(8) std::byte list[0x10]{};
  reinterpret_cast<void *(*)(void *)>(native_ui_module + 0x10AF0)(list);
  const auto *number = native_field<std::uint32_t *>(list, 8);
  for (void *officer : shown)
    if (auto **node = reinterpret_cast<void **(*)(void *, std::uint32_t, bool)>(native_ui_module + 0x11050)(
            reinterpret_cast<void *>(native_ui_module + 0x34C8620), number ? *number : 0x14000, true))
      *node = officer;
  reinterpret_cast<void (*)(void *, void *, bool)>(native_ui_module + 0x1E90D90)(card, list, true);
  reinterpret_cast<void (*)(void *)>(native_ui_module + 0x152F0)(list);
}

// The player's orders have changed (a list of officers was closed, or 자동 or 일괄해제 pressed). A researcher
// no longer ordered 기술 leaves his research (action 6); an officer newly ordered 기술 through a research card's
// list joins that card (action 5). The mod answers each with its cards, which is how its refusals are seen:
// such an officer gets no order at all.
void sync_work_researchers(void *window) {
  const auto ordered = work_ordered_researchers(window);
  std::vector<std::uint16_t> left, joined;
  for (const auto &card : work_researchers)
    for (std::uint16_t id : card)
      if (id && std::find(ordered.begin(), ordered.end(), id) == ordered.end())
        left.push_back(id);
  const int pending = std::exchange(work_research_pending, -1);
  if (pending >= 0)
    for (std::uint16_t id : ordered)
      if (!is_work_researcher(id))
        joined.push_back(id);
  for (std::uint16_t id : left)
    dispatch_mod_event(Event::WorkResearchRequested, 6 | (id << 16));
  for (std::uint16_t id : joined)
    dispatch_mod_event(Event::WorkResearchRequested, 5 | (pending << 8) | (id << 16));
  for (std::uint16_t id : joined)
    if (void *officer = work_officer(id); officer && !is_work_researcher(id))
      native_field<std::uint8_t>(officer, 0x351) = 0;
}

// The researchers the mod named are ordered 기술 when the work-order window opens (fill_work_candidates), on top
// of the orders the game already gave from what the officers proposed. Past the limit the window shows 11/10
// and its 「결정」 goes grey, so researchers beyond it are let go (action 6, the last named first): the orders
// the game gave stay as they were.
void trim_work_orders(void *window) {
  const auto listed = work_listed(window, 0x2F0);
  const auto ordered = [](void *officer) {
    return native_field<std::uint8_t>(officer, 0x351) != 0 || native_field<std::uint8_t>(officer, 0x352) != 0;
  };
  auto count = static_cast<int>(std::count_if(listed.begin(), listed.end(), ordered));
  const int limit = work_order_limit_field();
  std::vector<std::uint16_t> dropped;
  for (int card = work_all_cards - 1; card >= 0 && count > limit; --card)
    for (int slot = static_cast<int>(std::size(work_researchers[card])) - 1; slot >= 0 && count > limit; --slot) {
      const std::uint16_t id = work_researchers[card][slot];
      void *officer = id ? work_officer(id) : nullptr;
      if (!officer || std::find(listed.begin(), listed.end(), officer) == listed.end() ||
          native_field<std::uint8_t>(officer, 0x351) != work_research_duty ||
          native_field<std::uint8_t>(officer, 0x352) != 0)
        continue;
      native_field<std::uint8_t>(officer, 0x351) = 0;
      dropped.push_back(id);
      --count;
    }
  for (std::uint16_t id : dropped)
    dispatch_mod_event(Event::WorkResearchRequested, 6 | (id << 16));
}

// vf 0x2D0 of the work-order window (1E9E3F0): the officers are dealt to the cards by their orders (+351,
// read here), after anything that changed the orders; the count and the cost at the top are then worked out
// from the cards (1E9ABC0). So the orders are sorted out before it. The window's whole refresh (vf 0x298) is
// no use for that: it puts every order back to what the officers proposed.
std::uintptr_t native_work_refresh(void *window, std::uintptr_t a, std::uintptr_t b, std::uintptr_t c) {
  static bool syncing = false;
  const bool ours = window == work_research_window && work_research_governor;
  if (ours && !work_research_describing && !syncing) {
    syncing = true;
    if (std::exchange(work_research_listing, false))
      dispatch_mod_event(Event::WorkResearchRequested, 8);
    if (work_list_swapped)
      swap_work_list_settings();
    sync_work_researchers(window);
    syncing = false;
  }
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      work_refresh_hook.original)(window, a, b, c);
  if (ours)
    hide_work_researchers(window);
  return result;
}

// The same deal in the work-support window (its vf 0x2D0, 1E98DF0, by what the officers applied for).
std::uintptr_t native_work_suggest_fill(void *window, std::uintptr_t a, std::uintptr_t b, std::uintptr_t c) {
  const auto result = reinterpret_cast<std::uintptr_t (*)(void *, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(
      work_suggest_fill_hook.original)(window, a, b, c);
  if (window == work_research_window && !work_research_governor)
    hide_work_researchers(window);
  return result;
}

void install_work_research_tab(std::uintptr_t module) {
  const std::pair<std::uintptr_t, std::pair<void *, ui_detail::Hook *>> bindings[]{
      {0x1E9A670, {reinterpret_cast<void *>(&native_work_tab_changed), &work_tab_changed_hook}},
      {0x1E99190, {reinterpret_cast<void *>(&native_work_build), &work_build_hook}},
      {0x1E9E6E0, {reinterpret_cast<void *>(&native_work_decide_tab), &work_decide_tab_hook}},
      {0x1E9F3A0, {reinterpret_cast<void *>(&native_work_decide_build), &work_decide_build_hook}},
      {0x1E9EB80, {reinterpret_cast<void *>(&native_work_reset), &work_reset_hook}},
      {0x764BE0, {reinterpret_cast<void *>(&native_work_select), &work_select_hook}},
      {0x1E9A8F0, {reinterpret_cast<void *>(&native_work_detail_callback), &work_detail_callback_hook}},
      {0x1E9E3F0, {reinterpret_cast<void *>(&native_work_refresh), &work_refresh_hook}},
      {0x1E98DF0, {reinterpret_cast<void *>(&native_work_suggest_fill), &work_suggest_fill_hook}},
      {0x1E9F990, {reinterpret_cast<void *>(&native_work_apply), &work_apply_hook}},
      {0x1E9AAD0, {reinterpret_cast<void *>(&native_work_callback), &work_callback_hook}},
      {0x1452380, {reinterpret_cast<void *>(&native_work_assign), &work_assign_hook}},
      {0x175DBD0, {reinterpret_cast<void *>(&native_work_name), &work_name_hook}},
      {0x1AE4E50, {reinterpret_cast<void *>(&native_officer_order_name), &officer_order_name_hook}},
      {0x1AE5260, {reinterpret_cast<void *>(&native_officer_work_name), &officer_work_name_hook}},
      {0x15B6760, {reinterpret_cast<void *>(&native_work_exec_person), &work_exec_person_hook}},
      {0x1841030, {reinterpret_cast<void *>(&native_work_exec_exit), &work_exec_exit_hook}},
      {0x17983F0, {reinterpret_cast<void *>(&native_work_exec_name), &work_exec_name_hook}},
      {0x138D6B0, {reinterpret_cast<void *>(&native_work_result), &work_result_hook}},
      {0x15B3620, {reinterpret_cast<void *>(&native_work_coop), &work_coop_hook}},
      {0x1796340, {reinterpret_cast<void *>(&native_work_facility), &work_facility_hook}},
      {0x17963C0, {reinterpret_cast<void *>(&native_work_rate), &work_rate_hook}}};
  // 1726190(native_work_commit)·1C80A90(native_work_evaluate) are taken in tick_deferred_hooks: the cheat's
  // 「매월 평정」 checks and takes those two heads, so with it on they wait for the cheat to go first.
  for (const auto &[rva, binding] : bindings)
    if (const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(module + rva), binding.first)) {
      *binding.second = *hook;
      if (ui_detail::enable_hook(*binding.second) != 0)
        *binding.second = {};
    }
}
