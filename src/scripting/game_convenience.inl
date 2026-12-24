// 설정 한 줄에 속한 변경은 함께 적용하고 함께 되돌린다.
namespace game_convenience {
constexpr int owner = -10016;
struct Site {
  std::uintptr_t offset;
  std::vector<std::byte> original, replacement;
  std::vector<std::byte> condition{};
  std::uintptr_t equal{}, different{};
};

template<std::size_t N>
Site change(std::uintptr_t offset, std::array<std::byte,N> before, std::array<std::byte,N> after) {
  return {offset, {before.begin(),before.end()}, {after.begin(),after.end()}};
}

// 비교 결과를 보존한 채 원래 두 분기 중 하나로 돌아간다.
template<std::size_t N, std::size_t M>
Site conditional(std::uintptr_t offset, std::array<std::byte,N> before, std::array<std::byte,M> code,
                 std::uintptr_t equal, std::uintptr_t different) {
  static_assert(N >= 5);
  return {offset,{before.begin(),before.end()},{},{code.begin(),code.end()},equal,different};
}

struct Rule {
  const wchar_t *key, *name, *description;
  std::vector<Site> sites;
  std::atomic<bool> *toggle = nullptr;
  bool enabled = false;
  const wchar_t *error = nullptr;
};

// 도시 화면에서 발언 후보를 모을 때만 낚시꾼을 제외한다.
// 후보 검사 호출까지 저장한 레지스터 8개와 지역 변수 0x198바이트, 검사 호출의 복귀 주소 8바이트.
std::atomic<bool> skip_fisherman{false};
ui_detail::Hook candidate_hook{};
bool valid_speaker(void *candidate) {
  if (skip_fisherman.load() && reinterpret_cast<std::uintptr_t>(_ReturnAddress()) == native_ui_module + 0x179BFD3 &&
      native_field<std::uintptr_t>(_AddressOfReturnAddress(),0x1E0) == native_ui_module + 0x5D3F58) {
    const auto *root = *reinterpret_cast<std::byte **>(native_ui_module + 0x2E98BC8);
    const auto *speaker = native_field<void *>(candidate,0x10);
    if (speaker && speaker == *reinterpret_cast<void *const *>(root + 0x225C28)) {
      static std::atomic_flag reported{};
      if (!reported.test_and_set()) log_trait(L"도시 발언 후보에서 낚시꾼을 제외했습니다.");
      return false;
    }
  }
  return reinterpret_cast<bool (*)(void *)>(candidate_hook.original)(candidate);
}

using game::native_hex;
constexpr auto repeat_description = L"같은 상대와 다시 실행합니다. 실행 조건과 비용은 유지합니다. 변경 후 상대를 다시 방문하세요.";
Rule rules[] = {
  {L"TraitListHelp",L"목록 기재 설명 표시",L"무장 목록과 전투 부대정보에서 기재 이름에 마우스를 올리면 설명이 나타납니다.",{}},
  {L"TavernRotate",L"주점 청부 갱신",L"월별 고정은 같은 달 같은 도시의 구성을 유지합니다. 매번 변경은 청부 목록을 열 때마다 다시 뽑습니다. 진행 중인 시설 명령은 중복 배정하지 않습니다.",{},&rotate_tavern},
  {L"Action",L"행동력 무제한",L"주인공의 명령 비용을 0으로 바꿉니다. 단련 화면에는 원래 비용이 표시됩니다. 이미 쓴 행동력은 회복하지 않습니다.",{},&free_player_actions},
  {L"Give",L"선물 기증 무제한",repeat_description,
    {change(0x18799ff,native_hex("f7872003000000040000"),native_hex("f7872003000000000000"))}},
  {L"Talk",L"담화 실행 무제한",repeat_description,
    {change(0x1879eeb,native_hex("f6832003000004"),native_hex("f6832003000000"))}},
  {L"Duel",L"대련 실행 무제한",repeat_description,
    {change(0x1879168,native_hex("f7832003000000010000"),native_hex("f7832003000000000000"))}},
  {L"Debate",L"토론 실행 무제한",repeat_description,
    {change(0x1878ec8,native_hex("f7832003000000020000"),native_hex("f7832003000000000000"))}},
  {L"Mediation",L"중개 무제한",L"같은 달에 중개를 다시 실행합니다. 변경 후 자택에서 교류를 다시 여세요.",
    {change(0x18781ff,native_hex("8b88e4710000c1e90ef6c101"),native_hex("8b88e4710000c1e90ef6c100"))}},
  {L"Banquet",L"연회 무제한",L"한 달에 여러 번 연회를 개최합니다. 초대할 수 있는 무장과 비용은 필요합니다.",
    {change(0x1823e26,native_hex("f680e4710000027467"),native_hex("f680e4710000007467"))}},
  // 견문 보너스 유무에 따른 두 경로를 합쳐 증가량만 100으로 넘긴다.
  // 원작이 상한과 실제 증가분을 계산하며 다른 명령의 민심 증감은 건드리지 않는다.
  {L"Attitude",L"견문 시 민심 최대",L"견문을 실행한 시설의 민심을 100까지 올립니다.",
    {change(0x17896e2,native_hex("eb048b4c2464"),native_hex("909033c9b164"))}},
  {L"Training",L"단련 연출 생략",L"자택 단련에서 결과 연출을 건너뛰고 마무리 단계로 진행합니다.",
    {change(0x1827e4d,native_hex("488d0dfcc74301"),native_hex("4889d1eb589090"))}},
  {L"BanquetScene",L"연회 연출 생략",L"연회 참석 대사와 장면을 건너뛰고 결과를 처리합니다.",
    {change(0x181d7df,native_hex("e8bc88d7fe"),native_hex("9090909090")),
     change(0x181d856,native_hex("e84588d7fe"),native_hex("9090909090")),
     change(0x181d9da,native_hex("4885f67427"),native_hex("e927000000")),
     change(0x181dbee,native_hex("488b3d7b22cf01"),native_hex("e9b10300009090"))}},
  {L"Tavern",L"청부 무제한 (주점)",L"켜 둔 동안 본 원작 청부를 완료하면 같은 달 해당 주점에서 다시 받을 수 있습니다. 풍운 의뢰는 제외합니다.",{},&repeat_tavern},
  {L"Fisherman",L"낚시꾼 발언 생략",L"도시 오른쪽 아래의 다음 발언 후보에서 낚시꾼을 제외합니다.",{},&skip_fisherman},
  {L"Affinity",L"상성 인게임 표시",L"무장 상세 기본 탭에 상성 수치를 표시합니다. 상세창을 다시 여세요.",{},&show_affinity},
  {L"Grade",L"무장 등급 표시",L"무장 상세 기본 탭에 등급을 표시합니다. 상세창을 다시 여세요.",{},&show_grade},
  {L"Ronin",L"재야 장수 등장 알림",L"새로 등장하거나 발견돼 재야가 된 장수를 화면에 알립니다.",{},&watch_ronin},
  {L"OfficerChanges",L"사망장수 및 등용장수 알림",L"장수가 사망하거나 새 세력에 등용되면 화면에 알립니다.",{},&watch_officers},
  // 월을 읽는 레지스터만 다르다. 1·4·7·10월 중 하나와 같으면 기존 1월 처리로 진행한다.
  {L"Trait113",L"악역무도 · 평정월마다 발동",L"태수 도시의 금과 병사 증가, 치안 하락이 1·4·7·10월에 발동합니다. 회당 증감량은 유지합니다.",
    {conditional(0x1bd0918,native_hex("4180b9d2720000010f85b6010000"),
                 native_hex("50418a81d27200003c01740a3c0474063c0774023c0a58"),0x1bd0926,0x1bd0adc),
     conditional(0x1bd3454,native_hex("80b9d2720000010f8586030000"),
                 native_hex("508a81d27200003c01740a3c0474063c0774023c0a58"),0x1bd3461,0x1bd37e7)}},
  // 원래 지형 일치를 먼저 처리하고 산(7) 보정의 삼림(5) 조합만 추가한다.
  {L"Trait137",L"산도강습 · 삼림 이동 보정",L"산 이동 보정을 삼림에서도 받습니다. 병종별 이동력 표는 유지합니다.",
    {conditional(0x1394ca0,native_hex("3841087404"),
                 native_hex("384108740e3c07750a807b0805750480790805"),0x1394ca9,0x1394ca5)}},
  {L"Trait178",L"군규 · 군량 부족 예외",L"군량 부족으로 전의가 떨어질 때만 군규의 전의 하한 보정을 제외합니다.",{},&supply_morale_exception},
  {L"Trait117",L"수화폐월 · 무욕 및 신뢰 미만 허용",L"무욕 장수와 신뢰 미만 관계에도 수화폐월이 적용됩니다. 이성 조건은 유지합니다.",
    {change(0x1854da1,native_hex("0f8464020000"),native_hex("909090909090")),
     change(0x1854e03,native_hex("3c020f8500020000"),native_hex("3c050f8300020000"))}},
  {L"Trait128",L"노당익장 · 나이 제한 해제",L"노당익장의 두 나이 판정에서 기준을 60세에서 1세로 낮춥니다.",
    {change(0x13912ea,native_hex("80f93c0f93c0"),native_hex("80f9010f93c0")),
     change(0x139b59a,native_hex("80f93c0f93c0"),native_hex("80f9010f93c0"))}},
  {L"Trait149",L"경성 · 무욕 장수에게도 적용",L"경성의 두 판정에서 무욕 장수도 대상에 포함합니다. 이성 조건은 유지합니다.",
    {change(0x1859882,native_hex("740d"),native_hex("9090")),
     change(0x185d4a3,native_hex("0f95c3"),native_hex("b30190"))}},
  {L"FastJewel",L"보주 무제한 교체",L"보주 교체 횟수를 초기화합니다. 끄면 다음 교체부터 원작 제한이 적용됩니다.",{},&unlimited_jewel_changes},
  {L"UnlockedTactics",L"기재로 열린 전법 표시",L"기재로 사용 가능한 전법을 사용 가능 탭에도 표시합니다. 전법 목록을 다시 여세요.",{},&show_unlocked_tactics,true},
};
std::filesystem::path settings;
bool standalone = false;
constexpr int count_action = static_cast<int>(std::size(rules));
constexpr int intelligence_action = count_action + 1;
int intelligence_months = 0;
const wchar_t *intelligence_error = nullptr;

void set_intelligence_months(int months, bool save) {
  if (months == intelligence_months) return;
  auto instruction = [](int value) {
    if (!value) return native_hex("448bb088000000");
    auto fixed = native_hex("41c7c600000000");
    fixed[3] = static_cast<std::byte>(value);
    return fixed;
  };
  const auto before = instruction(intelligence_months), after = instruction(months);
  namespace win = platform::windows;
  const win::CodePatch patches[]{{native_ui_module+0x1BD0566,before,after}};
  if (win::commit_code_patches(patches) != win::CodePatchResult::Applied) {
    intelligence_error = L"첩보 기간을 변경하지 못했습니다. 명령 종료 후 다시 시도하세요.";
    return;
  }
  intelligence_months = months;
  intelligence_error = save && !WritePrivateProfileStringW(L"Game",L"Trait145Months",std::to_wstring(months).c_str(),settings.c_str())
    ? L"현재 실행에만 적용했습니다. 설정 파일을 저장하지 못했습니다." : nullptr;
}

constexpr unsigned minimums[]{0,3,4,5,6,8,10};
int count_choice = 0;
bool count_saved = true, pins_saved = true;
void set_pin(std::uint16_t id,bool on) {
  std::erase(pinned_tavern,id);
  if (on && pinned_tavern.size()<tavern_pin_limit) pinned_tavern.push_back(id);
  std::wstring order;
  for (auto number : pinned_tavern) order += std::to_wstring(number) + L" ";
  pins_saved = WritePrivateProfileStringW(L"Game",L"TavernPins",order.c_str(),settings.c_str()) != 0;
}

void set_count(int index, bool save) {
  count_choice = index;
  tavern_minimum.store(minimums[index]);
  count_saved = !save || WritePrivateProfileStringW(L"Game",L"TavernMinimum",
      std::to_wstring(minimums[index]).c_str(),settings.c_str());
}

ui_detail::Hook morale_floor_hook{};
int morale_floor(void *unit) {
  if (!supply_loss_unit || unit != supply_loss_unit)
    return reinterpret_cast<decltype(&morale_floor)>(morale_floor_hook.original)(unit);
  // 1E40520의 군규 가산만 생략하고 원작 하한·상한은 그대로 사용한다.
  const auto settings_base = reinterpret_cast<void *(*)()>(native_ui_module + 0x685840)();
  return (std::min)((std::max)(0,native_field<int>(settings_base,0x1ACC)),native_field<int>(settings_base,0x1AC8));
}

void apply(Rule &rule, bool on, bool save) {
  if (on == rule.enabled) return;
  rule.error = nullptr;
  if (rule.toggle) {
    const auto connect = [&](ui_detail::Hook &slot, std::uintptr_t offset, void *callback) {
      if (slot.original) return true;
      const auto hook = ui_detail::create_hook(reinterpret_cast<void *>(native_ui_module + offset),callback);
      if (!hook) return false;
      slot = *hook;
      if (ui_detail::enable_hook(slot) == 0) return true;
      ui_detail::remove_hook(slot);
      slot = {};
      return false;
    };
    if (on && rule.toggle == &supply_morale_exception &&
        !connect(morale_floor_hook,0x1E40520,reinterpret_cast<void *>(&morale_floor))) {
      rule.error = L"군규의 전의 하한 판정을 연결하지 못했습니다.";
      return;
    }
    if (on && rule.toggle == &skip_fisherman &&
        !connect(candidate_hook,0x16F0A10,reinterpret_cast<void *>(&valid_speaker))) {
      rule.error = L"발언 후보를 확인할 수 없습니다.";
      return;
    }
    rule.toggle->store(on);
  } else {
    namespace win = platform::windows;
    std::vector<win::CodePatch> patches;
    for (auto &site : rule.sites) {
      const auto address = native_ui_module + site.offset;
      if (!site.condition.empty() && site.replacement.empty()) {
        auto code = site.condition;
        const auto entry = win::allocate_code_near(address,code.size()+11);
        if (!entry) {
          rule.error = L"기재 판정용 메모리를 확보하지 못했습니다.";
          return;
        }
        const auto branch = [&](std::uintptr_t target) {
          const auto rel = static_cast<std::int32_t>(native_ui_module+target-(entry+code.size()+4));
          const auto bytes = std::bit_cast<std::array<std::byte,4>>(rel);
          code.insert(code.end(),bytes.begin(),bytes.end());
        };
        code.insert(code.end(),{std::byte{0x0F},std::byte{0x84}});
        branch(site.equal);
        code.push_back(std::byte{0xE9});
        branch(site.different);
        std::memcpy(reinterpret_cast<void *>(entry),code.data(),code.size());
        FlushInstructionCache(GetCurrentProcess(),reinterpret_cast<void *>(entry),code.size());
        site.replacement.assign(site.original.size(),std::byte{0x90});
        site.replacement[0] = std::byte{0xE9};
        const auto rel = static_cast<std::int32_t>(entry-(address+5));
        std::memcpy(site.replacement.data()+1,&rel,sizeof(rel));
      }
      const auto &expected = on ? site.original : site.replacement;
      const auto &next = on ? site.replacement : site.original;
      patches.push_back({address,expected,next});
    }
    const auto result = win::commit_code_patches(patches);
    if (result != win::CodePatchResult::Applied) {
      rule.error = result == win::CodePatchResult::Busy ?
        L"명령 실행 중입니다. 종료 후 다시 시도하세요." : L"게임 코드가 다르거나 변경할 수 없습니다.";
      log_trait(std::format(L"게임 편의 {} 변경 실패 {}",rule.key,static_cast<int>(result)));
      return;
    }
  }
  rule.enabled = on;
  if (save && !WritePrivateProfileStringW(L"Game",rule.key,on ? L"1" : L"0",settings.c_str()))
    rule.error = L"현재 실행에만 적용했습니다. 설정 파일을 저장하지 못했습니다.";
}

void initialize() {
  standalone = !overlay_cheat_present();
  if (standalone) {
    const std::uintptr_t original=native_ui_module+0x1E780;
    const auto callback=reinterpret_cast<std::uintptr_t>(&trait_help::update);
    for (auto offset : {0x2586AB0u,0x26F3800u}) {
      Site site{offset,{},{}};
      auto before=std::as_bytes(std::span(&original,1)), after=std::as_bytes(std::span(&callback,1));
      site.original.assign(before.begin(),before.end());
      site.replacement.assign(after.begin(),after.end());
      rules[0].sites.push_back(std::move(site));
    }
  }
  wchar_t path[MAX_PATH];
  const auto length = GetModuleFileNameW(nullptr,path,MAX_PATH);
  if (!length || length >= MAX_PATH) return;
  settings = std::filesystem::path(path).parent_path() / L"scripts" / L"game-convenience.ini";
  if (standalone) {
    const auto months = GetPrivateProfileIntW(L"Game",L"Trait145Months",0,settings.c_str());
    if (months <= 12) set_intelligence_months(months,false);
  }
  wchar_t pins[128]{};
  GetPrivateProfileStringW(L"Game",L"TavernPins",L"",pins,128,settings.c_str());
  std::wistringstream input(pins);
  for (unsigned id; pinned_tavern.size()<tavern_pin_limit && input>>id;)
    if (id && id<=tavern_request_last && std::ranges::find(pinned_tavern,id)==pinned_tavern.end())
      pinned_tavern.push_back(static_cast<std::uint16_t>(id));
  const auto count = GetPrivateProfileIntW(L"Game",L"TavernMinimum",0,settings.c_str());
  for (int i=1;i<static_cast<int>(std::size(minimums));++i)
    if (count == minimums[i]) set_count(i,false);
  for (auto &rule : rules)
    if (standalone || rule.toggle == &rotate_tavern)
      apply(rule,GetPrivateProfileIntW(L"Game",rule.key,rule.enabled,settings.c_str()) == 1,false);
}

void append(std::vector<PaletteItem> &items) {
  if (settings.empty()) return;
  bool editing_pins;
  {
    std::lock_guard guard(palette.text_lock);
    editing_pins = palette.open.load() && palette.expanded.load() && palette.group == tavern_pin_group;
  }
  if (editing_pins && tavern_choice_hook.original) {
    auto *root = *reinterpret_cast<std::byte **>(native_ui_module+0x2E98BC8);
    if (root && native_field<void *>(root,0xE0)) {
      const auto add = [&](std::uint16_t id,std::wstring_view title,unsigned cost) {
        const auto pin = std::ranges::find(pinned_tavern,id);
        PaletteItem item;
        item.owner = tavern_pin_owner;
        item.action = id;
        item.name = title;
        item.source = std::format(L"{}  ·  행동력 {}  ·  {}번",id>=tavern_request_first ? L"풍운" : L"원작",cost,id);
        item.current = pin != pinned_tavern.end();
        item.choices = {L"자동",L"고정"};
        if (item.current) item.source += std::format(L"  ·  고정 {}순위",pin-pinned_tavern.begin()+1);
        if (!item.current && pinned_tavern.size()==tavern_pin_limit) item.choices = {L"10건 고정 중"};
        item.description = pins_saved ? L"먼저 고정한 순서대로 배정합니다. 고정 해제 후 다시 고르면 마지막 순서가 됩니다. 명성 조건과 진행 중 의뢰, 시설 중복을 확인한 뒤 남는 자리는 자동으로 채웁니다." :
          L"현재 실행에만 적용했습니다. 고정 목록을 저장하지 못했습니다.";
        item.key = palette_fold(item.name+item.source);
        item.initials = palette_initials(item.name);
        items.push_back(std::move(item));
      };
      for (const auto &request : tavern_requests) add(request.id,request.title,tavern_request_cost);
      auto **missions = reinterpret_cast<std::byte **>(root+0x5759C0);
      static std::array<std::wstring,tavern_request_first> names;
      for (std::uint16_t id=1;id<tavern_request_first;++id) {
        auto *mission = missions[id];
        if (!mission || native_field<unsigned char>(mission,0x18)!=9) continue;
        auto &name = names[id];
        if (name.empty()) {
          auto *messages = reinterpret_cast<void *>(native_ui_module+0x2C64650);
          const auto *text = reinterpret_cast<const wchar_t *(*)(void *,unsigned)>(native_ui_module+0x171CEC0)(
              messages,0x107AC0u+native_field<std::uint16_t>(mission,0xA));
          if (text && *text) name = text;
        }
        if (!name.empty()) add(id,name,native_field<unsigned char>(mission,0x80));
      }
    }
  }
  if (standalone) {
    PaletteItem intel;
    intel.owner = owner;
    intel.action = intelligence_action;
    intel.name = L"잔병첩보 · 첩보 기간";
    intel.source = L"게임 편의";
    intel.current = intelligence_months;
    intel.choices = {L"기본"};
    for (int month = 1; month <= 12; ++month) intel.choices.push_back(std::to_wstring(month)+L"개월");
    intel.description = intelligence_error ? intelligence_error : L"다음 발동부터 적용합니다. 기본을 선택하면 원래 기간 계산을 사용합니다.";
    intel.key = palette_fold(intel.name+intel.source);
    intel.initials = palette_initials(intel.name);
    items.push_back(std::move(intel));
  }
  PaletteItem count;
  count.owner = owner;
  count.action = count_action;
  count.name = L"주점 청부 개수";
  count.source = L"게임 편의";
  count.choices = {L"기본",L"3건",L"4건",L"5건",L"6건",L"8건",L"10건"};
  count.current = count_choice;
  count.description = count_saved ?
    L"주점 목록을 다시 열면 적용합니다. 풍운 사용 시 기본 5건 중 2건, 10건 중 5건을 풍운 의뢰로 배정합니다. 후보가 부족하면 다른 의뢰로 보충합니다." :
    L"현재 실행에만 적용했습니다. 설정 파일을 저장하지 못했습니다.";
  count.key = palette_fold(count.name + count.source + count.description);
  count.initials = palette_initials(count.name);
  if (tavern_choice_hook.original) items.push_back(std::move(count));
  for (auto &rule : rules) {
    if (!standalone && rule.toggle != &rotate_tavern) continue;
    if (rule.toggle == &show_unlocked_tactics && !tactic_tab_installed) continue;
    if ((rule.toggle == &repeat_tavern || rule.toggle == &rotate_tavern) && !tavern_choice_hook.original) continue;
    PaletteItem item;
    item.owner = owner;
    item.action = static_cast<int>(&rule - rules);
    item.current = rule.enabled;
    item.name = rule.name;
    item.source = L"게임 편의";
    if (rule.toggle == &rotate_tavern) item.choices = {L"월별 고정",L"매번 변경"};
    else item.choices = {L"끔",L"켬"};
    item.description = rule.error ? rule.error : rule.description;
    if (rule.error) item.name += L" (확인 필요)";
    item.key = palette_fold(item.name + item.source + item.description);
    item.initials = palette_initials(item.name);
    items.push_back(std::move(item));
  }
}
} // namespace game_convenience
