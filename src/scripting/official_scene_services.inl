// PK 1.1.3: 12FD9F0 calls the five presentation handlers twice, first
// with probe=true, then for playback. Selection, results (12FDD35) and
// cooldown (12FDDC8) remain entirely in the original event runner.
namespace official_playback {
using namespace s8::official_scene;
using Handler=bool (*)(Byte*,bool);
constexpr std::uintptr_t handlers[]={0x12FEBF0,0x12FEAE0,0x12FE9D0,0x12FE8C0,0x12FE8B0};

struct Scene {
  Record record{};
  std::atomic<bool> played{false};
};

std::array<std::shared_ptr<Scene>,101> by_slot{};
std::uint64_t session{};

Word resolve(Byte *root,Byte *line,Word kind,Word value) {
  Byte *officer=nullptr;
  if(kind==2 || kind==3){
    if(!value || value>(kind==2?11:5) || !native_field<void*>(root,0xE0))return 0;
    officer=reinterpret_cast<Byte*(*)(Word)>(native_ui_module+(kind==2?0x12FC660:0x12FC110))(value);
  }else if(value && value<=5200)officer=native_field<Byte*>(root,0x21BDF0+value*8);

  if(!officer || !*reinterpret_cast<void***>(officer))return 0;

  auto **vt=*reinterpret_cast<void***>(officer);
  if(!reinterpret_cast<bool(*)(void*)>(vt[0x48/8])(officer))return 0;
  if(kind<=3 && reinterpret_cast<bool(*)(void*)>(native_ui_module+0x17B74D0)(officer))return 0;

  auto id=word(officer+8);
  if(!id || id>5199 || id>=5101 || !word(line+12))return 0;

  return kind==2 && value==1?hero:id;
}

bool play(Byte *line){
  std::shared_ptr<Scene> entry;
  Byte *obj=nullptr,*root=nullptr;
  int index=0;

  {
    std::lock_guard guard(native_ui_mutex);
    if(!session || game_publication.epoch!=session)return false;

    root=*reinterpret_cast<Byte**>(native_ui_module+0x2E98BC8);
    if(!root)return false;

    for(int i=1;i<=100;++i){
      if(!by_slot[i])continue;

      auto *candidate=native_field<Byte*>(root,0x58B198+8*i);
      if(!candidate)continue;

      auto distance=reinterpret_cast<std::uintptr_t>(line)-reinterpret_cast<std::uintptr_t>(candidate)-line_offset;
      if(distance>=max_lines*line_stride || distance%line_stride)continue;

      entry=by_slot[i];
      obj=candidate;
      index=static_cast<int>(distance/line_stride);
      break;
    }
  }

  if(!entry)return false;

  const Record &record=entry->record;
  if(index!=record.first())return entry->played.load() && record.matches(obj);

  entry->played=false;
  if(!record.matches(obj)){
    log_trait(L"공식 이벤트 · 게임에 읽힌 내용이 달라 기본 연출 유지");
    return false;
  }

  // No dispatch or UI lock across a wait. Do not release another story's
  // held layer, song or title if an event is already in progress.
  if(held_slot || held_scene || held_layer || held_title.cell || hidden_city_view)return false;

  auto words=compose(record,[&](int i,Word kind,Word value){
    return resolve(root,obj+line_offset+line_stride*i,kind,value);
  });
  if(words.empty()){
    log_trait(L"공식 이벤트 · 화자를 확인할 수 없어 기본 연출 유지");
    return false;
  }

  const auto arg=record.place | (std::uint64_t(record.music)<<16);
  const auto result=play_event_talk_waiting(last_scene_event,arg,words.data(),words.size()*sizeof(Word));
  entry->played=result>=0;
  wchar_t msg[140];
  swprintf_s(msg,L"공식 이벤트 %03u ID %03u · 배경 %u 음악 %u 배치 %u · 풍운 연출 상태 %lld",
      record.slot(),record.id(),record.place,record.music,record.layout,static_cast<long long>(result));
  log_trait(msg);

  return result>=0;
}

template<int I>
bool dispatch(Byte *line,bool probe) {
  if(!probe && line && reinterpret_cast<std::uintptr_t>(_ReturnAddress())==native_ui_module+0x12FDD2E){
    try{if(play(line))return true;}
    catch(...){log_trait(L"공식 이벤트 · 연출 준비 실패, 기본 대사로 계속");}
  }

  return reinterpret_cast<Handler>(native_ui_module+handlers[I])(line,probe);
}

// This is only the five-entry presentation table. Other tables immediately
// before and after it contain the condition and effect callbacks.
bool connect(bool enable){
  static bool installed=false;
  const Handler callbacks[]={dispatch<0>,dispatch<1>,dispatch<2>,dispatch<3>,dispatch<4>};
  if(!enable && !installed)return true;

  auto **table=reinterpret_cast<void**>(native_ui_module+0x2595AB8);
  for(int i=0;i<5;++i){
    auto *expected=
        installed?reinterpret_cast<void*>(callbacks[i]):reinterpret_cast<void*>(native_ui_module+handlers[i]);
    if(table[i]!=expected)return false;
  }

  if(enable==installed)return true;

  DWORD old{};
  if(!VirtualProtect(table,sizeof(callbacks),PAGE_READWRITE,&old))return false;

  for(int i=0;i<5;++i)
    InterlockedExchangePointer(table+i,
      enable?reinterpret_cast<void*>(callbacks[i]):reinterpret_cast<void*>(native_ui_module+handlers[i]));
  VirtualProtect(table,sizeof(callbacks),old,&old);
  installed=enable;

  return true;
}
} // namespace official_playback

std::int64_t set_official_scenes(std::uint64_t epoch,std::int64_t argument,const void *data,std::uint32_t bytes){
  using namespace official_playback;
  if(!epoch || argument || bytes%sizeof(Record) || bytes>100*sizeof(Record) || (bytes && !data))
    return static_cast<int>(Status::InvalidApi);

  decltype(by_slot) next{};
  for(std::size_t offset=0;offset<bytes;offset+=sizeof(Record)){
    auto item=std::make_shared<Scene>();
    std::memcpy(&item->record,static_cast<const Byte*>(data)+offset,sizeof(Record));
    const int slot=item->record.slot();
    if(!item->record.valid() || next[slot])return static_cast<int>(Status::InvalidApi);

    next[slot]=std::move(item);
  }

  std::lock_guard lock(native_ui_mutex);
  if(bytes ? epoch!=game_publication.epoch : epoch!=official_playback::session)
    return static_cast<int>(Status::StaleSession);
  if(!official_playback::connect(bytes!=0))return static_cast<int>(Status::InvalidBinding);

  by_slot.swap(next);
  official_playback::session=bytes?epoch:0;
  return bytes/sizeof(Record);
}
