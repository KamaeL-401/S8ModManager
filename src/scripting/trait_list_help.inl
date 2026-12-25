// 원작 목록이 현재 그리는 열의 이름을 읽는다. 그리기 스레드에는 문자열과 위치만 넘긴다.
namespace trait_help {
std::mutex guard;
std::wstring caption, description;
std::atomic<ULONGLONG> until{};
ImVec2 position{};

void inspect(void *core) {
  static thread_local struct Hover {
    void *list{}, *row{};
    int column{};
    ULONGLONG start{}, next{};
  } hover;
  auto now = GetTickCount64();
  if (now < hover.next && core == hover.list) return;

  hover.next = now + 50;
  std::int64_t x{}, y{};
  if (!game_cursor(x,y)) return;

  auto *parent = native_field<void *>(core,8);
  if (!parent || native_field<void *>(parent,0x140)!=core) return;

  auto *columns = native_field<std::byte *>(core,0x1E8);
  if (!columns || native_field<void *>(parent,0x170)!=columns) return;

  for (auto *p=core; p; p=native_field<void *>(p,8)) {
    x-=static_cast<int>(native_field<float>(p,0x20));
    y-=static_cast<int>(native_field<float>(p,0x24));
  }

  if (x<0 || y<0 || x>=native_field<int>(core,0x28) || y>=native_field<int>(core,0x2C)) return;

  auto **rows=native_field<void **>(core,0x1D0);
  auto *scroll=native_field<void *>(core,0x188);
  auto *layout=native_field<void *>(core,0x148);
  if (!rows || !scroll || !layout) return;

  auto *body=native_field<void *>(layout,0x20);
  auto *grid=body ? native_field<void *>(body,0x20) : nullptr;
  const int pitch=grid ? native_field<short>(grid,0x66) : 0;
  if (pitch<=0) return;

  const auto row=(y+native_field<int>(scroll,0x1B4))/pitch;
  if (row<0 || row>=native_field<int>(core,0x1D8) || !rows[row]) return;

  const auto tab=native_field<unsigned>(core,0x1F0);
  auto *tabs=native_field<void *>(core,0x1E0);
  if (!tabs || tab>=64) return;

  auto *ids=native_field<int *>(tabs,24*tab);
  auto **cells=native_field<void **>(parent,0x220);
  auto **end=native_field<void **>(parent,0x228);
  if (!ids || !cells || !end) return;

  int count=0;
  while (count<64 && ids[count]!=-1) ++count;
  const auto lead=end-cells-count;
  if (lead<0 || lead>1 || count==64) return;

  const bool battle=native_field<std::uintptr_t>(core,0)==native_ui_module+0x26F37F8;
  const int first=battle ? 87 : 115;
  const int last=battle ? (std::find(ids,ids+count,95)==ids+count ? 92 : 95) : 117;

  for (int i=0;i<count;++i) {
    auto *cell=cells[i+lead];
    if (!cell || ids[i]<first || ids[i]>last) continue;

    const auto left=native_field<float>(cell,0x20);
    if (x<left || x>=left+native_field<int>(cell,0x28)) continue;

    if (hover.list!=core || hover.row!=rows[row] || hover.column!=ids[i]) {
      hover={core,rows[row],ids[i],now,now+50};
      until.store(0);
      return;
    }

    if (now-hover.start<220) return;

    using Text = const wchar_t *(*)(void *);
    const auto get=native_field<Text>(columns,0x58*ids[i]+0x18);
    const auto *value=get ? get(rows[row]) : nullptr;
    if (!value || !*value || !std::wcscmp(value,L"---")) return;

    const std::wstring name(value);
    std::lock_guard lock(guard);
    if (name!=caption || now>=until.load()) {
      caption=name;
      description.clear();

      for (unsigned id=1;id<=254;++id) {
        Personality trait{};
        if (invoke_engine(Operation::GetPersonality,id,0,&trait,sizeof(trait),0)!=1) continue;

        auto *record=reinterpret_cast<void *>(trait.memory.address);
        auto *title=reinterpret_cast<Text>(native_ui_module+0x170E2D0)(record);
        if (!title || name!=title) continue;

        if (auto *text=reinterpret_cast<Text>(native_ui_module+0x170ABB0)(record)) description=text;
        break;
      }
    }

    std::int64_t mx{},my{};
    if (game_cursor(mx,my)) position={float(mx)/1920,float(my)/1080};
    until.store(now+150);

    return;
  }
}

std::uintptr_t update(void *core,std::uintptr_t b,std::uintptr_t c,std::uintptr_t d) {
  if (!palette.open.load()) inspect(core);
  return reinterpret_cast<decltype(&update)>(native_ui_module+0x1E780)(core,b,c,d);
}
}
