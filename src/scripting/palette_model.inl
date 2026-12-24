constexpr int workbench_owner = -10015;
constexpr int tavern_pin_owner = -10017;
constexpr int standalone_editor = -10018;
constexpr std::wstring_view editor_pages[]{L"보주 편집",L"기재 편집",L"무장 기재 배정"};
int editor_page_id(std::wstring_view group) {
  for (int i=0;i<3;++i) if (editor_pages[i]==group) return i+1;
  return 0;
}
constexpr std::wstring_view tavern_pin_group = L"청부 고정 목록";
bool only_tavern_pins = false;
struct PaletteItem {
  int owner = 0, action = 0, current = 0;
  int draft = -1; // ←→ 로 고른 값(-1 은 없음). Enter/Space 를 눌러야 적용한다
  std::wstring name, source, description;
  std::vector<std::wstring> choices;
  std::wstring key, initials; // 찾기용: 띄어쓰기를 뺀 이름·출처·설명, 이름 초성
  std::uint64_t changed_at = 0; // 팔레트에서 바꾼 순서(빈 검색칸에서 최근 것이 위로)
  // 줄 순서에 쓰는 값. 열 때와 검색이 바뀔 때만 changed_at 을 옮긴다: 열린 채 적용한 줄이 위로 뛰면 고른 자리가
  // 다른 줄을 가리켜 잘못 바꾸게 된다.
  std::uint64_t shown_at = 0;
};

struct PaletteChange {
  int owner = 0, action = 0, value = 0;
};

struct PaletteList {
  std::vector<PaletteItem> items; // 아래 모두 palette.text_lock 으로 지킨다
  std::vector<PaletteChange> pending;
  int selected = 0, scroll = 0;
  std::uint64_t change_count = 0;
} palette_list;

constexpr int palette_visible_rows = 8;

// TitleSettings.TravelQuality는 시작 화면에서만 바꾼다.
bool title_only_option(const OptionsTabState &tab, const OptionRowState &row) {
  return tab.label == L"풍운" && row.action == 0x7FFF;
}

std::wstring palette_fold(std::wstring_view text) {
  std::wstring folded;
  for (const wchar_t ch : text)
    if (!std::iswspace(ch))
      folded.push_back(static_cast<wchar_t>(std::towlower(ch)));
  return folded;
}

// 한글 음절의 첫소리(ㄱ~ㅎ, 호환 자모). 음절이 아니면 그 글자 그대로.
std::wstring palette_initials(std::wstring_view text) {
  static constexpr std::array<wchar_t, 19> leads{L'ㄱ', L'ㄲ', L'ㄴ', L'ㄷ', L'ㄸ', L'ㄹ', L'ㅁ', L'ㅂ', L'ㅃ', L'ㅅ',
                                                 L'ㅆ', L'ㅇ', L'ㅈ', L'ㅉ', L'ㅊ', L'ㅋ', L'ㅌ', L'ㅍ', L'ㅎ'};
  std::wstring result;
  for (const wchar_t ch : palette_fold(text))
    result.push_back(ch >= 0xAC00 && ch <= 0xD7A3 ? leads[(ch - 0xAC00) / 588] : ch);
  return result;
}

bool palette_is_initial(wchar_t ch) { return ch >= 0x3131 && ch <= 0x314E; }

bool palette_matches(const PaletteItem &item, const std::wstring &query) {
  if (query.empty())
    return true;
  if (item.key.find(query) != std::wstring::npos)
    return true;
  return std::ranges::all_of(query, palette_is_initial) && item.initials.find(query) != std::wstring::npos;
}

// 자체 창은 분야별 고정 순서로 표시하고, 기존 팔레트만 최근 사용 순서를 따른다.
constexpr std::wstring_view quick_group = L"빠른 설정", recent_group = L"최근 사용";
std::wstring_view palette_group(const PaletteItem &item) {
  if (item.owner == standalone_editor) return item.source;
  if (item.owner == tavern_pin_owner) return tavern_pin_group;
  if (item.owner == cheat_palette::editor_owner)
    return L"편집기";
  const auto &name = item.name;
  const auto has = [&](std::initializer_list<std::wstring_view> words) {
    return std::ranges::any_of(words, [&](auto word) { return name.contains(word); });
  };
  if (item.source == L"인공지능") {
    if (has({L"전투:",L"거점"})) return L"전장 전술";
    if (has({L"수송",L"무장",L"태수",L"군량",L"징병",L"수입",L"내정",L"채우기"})) return L"배치와 보급";
    if (item.action >= 100 && item.action != 900) return L"세부 수치";
    return L"출진과 전략";
  }
  if (item.source == L"풍운") {
    if (has({L"기법 상한"})) return L"기법 상한";
    if (has({L"지책",L"비책",L"이간"})) return L"비책";
    if (has({L"사병",L"평정",L"전역",L"명성",L"지도"})) return L"도시와 사병";
    return L"연구와 생산";
  }
  if (item.source == L"모드") return L"모드 관리";
  if (item.source != L"통합치트" && item.source != L"게임 편의") return item.source;
  if (item.source == L"게임 편의" && has({L"수화폐월 ·",L"노당익장 ·",L"경성 ·",L"악역무도 ·",
                                         L"산도강습 ·",L"군규 ·",L"잔병첩보 ·"}))
    return L"기재와 보주";
  if (has({L"연출 생략",L"발언 생략"})) return L"연출 생략";
  if (has({L"평정",L"태수",L"군단",L"군사",L"관직",L"도독",L"관작",L"후계자",L"방랑군"})) return L"평정과 관직";
  if (has({L"알림",L"위젯",L"표시",L"로그",L"배속",L"BGM",L"총대장 우선"})) return L"표시와 음악";
  if (has({L"전투",L"전법",L"원군",L"수비",L"공격",L"접전",L"포로",L"포박",L"포탑",L"공방",L"부대",L"출전",L"선공",L"복병",L"전장"})) return L"전투와 포로";
  if (has({L"기재",L"보주",L"강행개문",L"습득"})) return L"기재와 보주";
  if (has({L"무장",L"교류",L"등용",L"인연",L"상극",L"경애",L"친밀",L"공명",L"담화",L"기증",L"토론",L"대련",L"중개",L"선물",L"연회",L"능력"})) return L"무장과 교류";
  return L"내정과 생활";
}

bool quick_setting(const PaletteItem &item) {
  return (item.source == L"게임 편의" && (item.name.contains(L"무제한") || item.name.starts_with(L"주점 청부"))) ||
         item.name == L"컴퓨터 세력의 호전성" ||
         item.name == L"자동 업데이트" || item.name == L"통합치트 연결" || item.name == L"행동력 무제한" ||
         item.name == L"게임 속도 배속" || item.name == L"매월 평정 실시" || item.name == L"청부 무제한 (주점)" ||
         item.name == L"외출 지도 품질" || item.name == L"전투: 도착한 원군도 즉시 행동";
}

std::vector<int> palette_filtered() {
  const std::wstring query = palette_fold(palette.query + palette.composition);
  const bool full = palette.expanded;
  std::vector<int> found;
  for (int i = 0; i < static_cast<int>(palette_list.items.size()); ++i) {
    const auto &item = palette_list.items[i];
    if (item.owner == standalone_editor) {
      // 전용 편집 화면에서 숨겨진 행에 키 입력을 전달하지 않는다.
      if (full && item.action && palette.group==editor_pages[2] && palette.group==item.source && palette_matches(item,query))
        found.push_back(i);
      continue;
    }
    if (full && editor_page_id(palette.group)) continue;
    if ((item.owner == tavern_pin_owner) != (full && palette.group == tavern_pin_group)) continue;
    if (item.owner == tavern_pin_owner && only_tavern_pins && !item.current) continue;
    if (full && item.owner == workbench_owner)
      continue;
    if (full && query.empty() && !palette.group.empty()) {
      if (palette.group == quick_group ? !quick_setting(item) :
          palette.group == recent_group ? !item.shown_at : palette_group(item) != palette.group)
        continue;
    }
    if (palette_matches(item,query))
      found.push_back(i);
  }
  if (query.empty() && (!full || palette.group == recent_group))
    std::ranges::stable_sort(found, std::greater{}, [](int i) {
      return palette_list.items[static_cast<std::size_t>(i)].shown_at;
    });
  return found;
}

// 고른 줄. text_lock 안에서 부른다.
PaletteItem *selected_palette_item() {
  const auto found = palette_filtered();
  if (palette_list.selected < 0 || palette_list.selected >= static_cast<int>(found.size()))
    return nullptr;
  return &palette_list.items[static_cast<std::size_t>(found[static_cast<std::size_t>(palette_list.selected)])];
}

void drop_palette_drafts() {
  for (auto &item : palette_list.items)
    item.draft = -1;
}

void switch_palette_locked(bool expanded) {
  palette.expanded = expanded;
  palette.query.clear();
  palette.composition.clear();
  palette.group = expanded ? quick_group : std::wstring_view{};
  palette_list.selected = palette_list.scroll = 0;
  drop_palette_drafts();
  ++palette.text_version;
}

// 방향키와 설정창에서 같은 대기값을 쓴다.
void pick_palette_locked(int step) {
  auto *item = selected_palette_item();
  if (!item || item->choices.size() < 2)
    return;
  const int from = item->draft >= 0 ? item->draft : item->current;
  const int value = std::clamp(from + step, 0, static_cast<int>(item->choices.size()) - 1);
  item->draft = value == item->current ? -1 : value;
  ++palette.text_version;
}

void close_palette();

// Enter/Space confirms a setting or opens the selected editor.
void commit_palette_locked() {
  auto *item = selected_palette_item();
  if (!item)
    return;
  if (item->owner == workbench_owner) {
    switch_palette_locked(true);
    return;
  }
  if (item->owner == standalone_editor && item->choices.size()==1) {
    palette_list.pending.push_back({item->owner,item->action,0});
    palette.query.clear();
    palette.composition.clear();
    palette_list.selected = palette_list.scroll = 0;
    item->draft = -1;
    ++palette.text_version;
    return;
  }
  if (item->owner == cheat_palette::editor_owner) {
    close_palette(); // Give the editor the next input after the launch key is released.
  } else {
    if (item->draft < 0 || item->draft == item->current)
      return;
    item->current = item->draft;
    item->draft = -1;
  }
  item->changed_at = ++palette_list.change_count;
  palette_list.pending.push_back({item->owner, item->action, item->current});
  ++palette.text_version;
}

void move_palette_selection(int step) {
  std::lock_guard guard(palette.text_lock);
  const int count = static_cast<int>(palette_filtered().size());
  if (count == 0)
    return;
  auto &selected = palette_list.selected;
  const int moved = std::clamp(selected + step, 0, count - 1);
  if (moved != selected)
    drop_palette_drafts(); // 다른 줄로 가면 적용하지 않은 값은 버린다
  selected = moved;
  palette_list.scroll = std::clamp(palette_list.scroll, std::max(0, selected - palette_visible_rows + 1), selected);
  ++palette.text_version;
}

std::wstring palette_value_text(const PaletteItem &item) {
  if (item.owner == cheat_palette::editor_owner || item.owner == workbench_owner)
    return L"실행";
  const auto &value = item.choices[static_cast<std::size_t>(item.draft >= 0 ? item.draft : item.current)];
  return item.choices.size() == 2 ? L"[ " + value + L" ]" : L"◀ " + value + L" ▶";
}
