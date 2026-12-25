// 정보 → 기타 → 병종. 원본은 1CF56A7에서 세계의 0~20번만 순회한다.
// 출진용 vector와 달리 이 화면은 두 탭이 같은 ptr_list<SoldierTypeData *>를 쓴다.
namespace soldier_info {
ui_detail::Hook name_hook{}, description_hook{}, dialog_hook{};

const OwnSoldierType *own_type(const std::byte *record) {
  for (std::size_t i = 0; i < std::size(soldier_catalog()); ++i)
    if (record == own_soldier_records[i])
      return &soldier_catalog()[i];
  return nullptr;
}

// 이름으로 정렬할 때도 같은 이름을 읽는다. hid.dll의 네 행은 다른 모드가
// 채워 둔 글자가 있으면 그대로 사용하고, 빈 칸만 병종 번호로 보완한다.
template <bool Description>
const wchar_t *text(const std::byte *record) {
  if (record) {
    if constexpr (!Description) {
      const auto id = std::to_integer<unsigned>(record[8]);
      for (const auto &change : soldier_settings().changes)
        if (change.id == id && !change.name.empty())
          return change.name.c_str();
    }

    // 19318 + 21부터는 무효·충차·투석 등이다. 공용 글자 표에는 쓰지 않는다.
    if (const auto *own = own_type(record))
      return Description ? own->description.c_str() : own->name.c_str();
  }

  auto &hook = Description ? description_hook : name_hook;
  const auto *original = reinterpret_cast<decltype(&text<Description>)>(hook.original)(record);
  if (!record || (original && *original))
    return original;

  const auto id = std::to_integer<unsigned>(record[8]);
  if (id < first_extra_soldier_type || id > last_extra_soldier_type)
    return original;

  const auto index = id - first_extra_soldier_type;
  return Description ? soldier_settings().descriptions[index].c_str() : extra_soldier_type_names[index];
}

void append_own_types(void *list) {
  sync_soldier_table();
  std::array<std::byte *, std::size(own_soldier_records)> records{};

  {
    std::lock_guard lock(soldier_table_mutex);
    if (!soldier_table || !soldier_table_world || soldier_table_world != soldier_world())
      return;

    auto **slots = reinterpret_cast<std::byte **>(soldier_table);
    for (std::size_t i = 0; i < soldier_catalog().size(); ++i) {
      const auto id = soldier_catalog()[i].id;
      if (slots[id] == own_soldier_records[i] && slots[id][8] == std::byte{id})
        records[i] = slots[id];
    }
  }

  // 1A0C0은 둘째 인자가 가리키는 포인터 값을 복사한다. 원본 17~20번은 이미 목록에 있다.
  const auto append = reinterpret_cast<void (*)(void *, std::byte **)>(native_ui_module + 0x1A0C0);
  for (auto &entry : records)
    if (entry)
      append(list, &entry);
}

// 1CF574D에서 호출하는 병종정보 전용 대화창. Win64의 레지스터 4개와
// 스택 인자 11개([rsp+20h]~[rsp+70h])를 원본에 그대로 전달한다.
using Arg = std::uintptr_t;

Arg open(void *dialog, void *list, Arg a3, Arg a4, Arg layout, Arg a6, Arg a7, Arg a8,
         Arg a9, Arg a10, Arg a11, Arg a12, Arg a13, Arg a14, Arg a15) {
  if (list && static_cast<std::uint32_t>(layout) == 0x52E &&
      native_field<Arg>(list, 0) == native_ui_module + 0x25BFCB8)
    append_own_types(list);
  return reinterpret_cast<decltype(&open)>(dialog_hook.original)(
      dialog, list, a3, a4, layout, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
} // namespace soldier_info

void install_soldier_info(std::uintptr_t module) {
  const auto bind = [module](std::uintptr_t rva, auto callback, ui_detail::Hook &hook) {
    const auto binding =
        ui_detail::create_hook(reinterpret_cast<void *>(module + rva), reinterpret_cast<void *>(callback));
    if (!binding)
      return false;

    hook = *binding;
    if (ui_detail::enable_hook(hook) == 0)
      return true;

    ui_detail::remove_hook(hook);
    hook = {};
    return false;
  };

  // 설명을 분리하지 못하면 공용 병기명이 노출되므로 새 행은 추가하지 않는다.
  if (!bind(0x1713F20, &soldier_info::text<false>, soldier_info::name_hook) ||
      !bind(0x1AD03F0, &soldier_info::text<true>, soldier_info::description_hook) ||
      !bind(0x6BF210, &soldier_info::open, soldier_info::dialog_hook))
    log_trait(L"[병종정보] 화면 연결 실패. 원본 목록을 유지합니다.");
}
