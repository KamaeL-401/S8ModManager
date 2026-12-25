// cl /std:c++20 /utf-8 /EHsc OfficialSceneChecks.cpp
// Optional argument: read-only S8RUSREV.bin. No game or loaded game modules.
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <memory>
#include <cassert>
#include <fstream>
#include <mutex>
#include <cstdio>
#include "../../src/scripting/official_scene.h"

namespace {
using namespace s8::official_scene;
std::uintptr_t native_ui_module;
std::mutex native_ui_mutex;
struct { std::uint64_t epoch=9; } game_publication;
enum class Status { InvalidApi=-1,InvalidBinding=-2,StaleSession=-3 };
bool held_scene,held_slot,held_layer,hidden_city_view;
struct { bool cell; } held_title;
constexpr Word last_scene_event=1150;

template<class T> T& native_field(void* ptr,int offset){return *reinterpret_cast<T*>(static_cast<Byte*>(ptr)+offset);}
void log_trait(const wchar_t*){}
int plays,play_result;

int play_event_talk_waiting(Word event,std::uint64_t arg,Word* words,std::size_t bytes){
  assert(event==1150 && arg==(11|(22<<16)) && words[0]==0xffff && bytes>16);
  assert(native_ui_mutex.try_lock());
  native_ui_mutex.unlock();
  ++plays;

  return play_result;
}
#include "../../src/scripting/official_scene_services.inl"

using Object=std::array<Byte,0x798>;

Object unpack(const Record &r){
  Object o{};
  auto p=r.data.data();
  std::memcpy(&o[8],p,64);
  std::memcpy(&o[0x86],p+64,6);

  for(int j=0;j<5;j++){
    auto c=&o[144+j*24],e=&o[1844+j*20],s=&o[264+j*316];
    std::memcpy(c,p+70+j*22,4);
    std::memcpy(c+8,p+74+j*22,16);
    std::memcpy(e,p+180+j*20,2);
    std::memcpy(e+4,p+182+j*20,16);
    std::memcpy(s,p+280+j*314,2);
    std::memcpy(s+4,p+282+j*314,310);
  }

  return o;
}

void sample(const Record& r){
  assert(r.valid());
  auto o=unpack(r);
  o[0x94]=1;
  o[0x8c]=12;
  assert(r.matches(o.data()));

  for(int offset:{8,10,134,144,152,1844,1848,264,268,276}){
    o[offset]^=1;
    assert(!r.matches(o.data()));
    o[offset]^=1;
  }

  if(r.first()==5)return;

  auto words=compose(r,[](int,Word k,Word v){return k==2 && v==1?hero:k<4?Word(440):v;});
  assert(words.size()>2 && words[0]==65535);
  std::size_t pos=words[1]+2;

  for(int j=0;j<5;j++){
    auto *line=r.line(j);
    if(!word(line))continue;

    assert(pos+6<=words.size());
    auto len=words[pos+5];
    assert(len && len<=150 && pos+6+len<=words.size());
    assert(!std::memcmp(line+10,words.data()+pos+6,len*2));
    pos+=6+len;
  }

  assert(pos==words.size());
}
}

int wmain(int argc,wchar_t **argv){
  Record r{11,22,3,0,{}};
  if(argc>1){
    std::ifstream input(argv[1],std::ios::binary);
    input.seekg(18);
    int count=0;

    for(int i=0;i<100;++i){
      assert(input.read(reinterpret_cast<char*>(r.data.data()),1850));
      if(r.id()){
        sample(r);
        ++count;
      }
    }

    std::printf("File records checked: %d\n",count);
  }

  r.data.fill(0);
  r.data[0]=1;
  r.data[2]='X';
  r.data[64]=3;

  for(int i:{1,3,4}){
    auto *p=r.data.data()+280+i*314;
    p[0]=1;
    p[10]='a'+i;
  }

  sample(r);
  auto o=unpack(r);
  std::vector<Byte> module(0x2e99000),world(0x58b500);
  native_ui_module=reinterpret_cast<std::uintptr_t>(module.data());

  native_field<Byte*>(module.data(),0x2e98bc8)=world.data();
  native_field<Byte*>(world.data(),0x58b1a0)=o.data();
  auto **table=reinterpret_cast<void**>(&module[0x2595ab8]);
  for(int i=0;i<5;i++)table[i]=module.data()+official_playback::handlers[i];
  assert(set_official_scenes(8,0,&r,sizeof(r))<0);
  assert(set_official_scenes(9,0,&r,sizeof(r))==1);

  for(int run=1;run<=2;++run){
    for(int i:{1,3,4})assert(official_playback::play(&o[264+i*316]));
    assert(plays==run);
  }

  play_result=-1;
  for(int i:{1,3,4})assert(!official_playback::play(&o[264+i*316]));
  assert(plays==3);
  o[0x86]=8;
  assert(!official_playback::play(&o[580]) && plays==3);
  assert(set_official_scenes(9,0,nullptr,0)==0);
  for(int i=0;i<5;i++)assert(table[i]==module.data()+official_playback::handlers[i]);
  assert(!official_playback::play(&o[580]));
  r.data[280+314]=2;
  r.data[282+314]=1;
  r.data[280+314*3]=4;
  r.data[282+314*3]=42;

  auto actor=[](int,Word k,Word v){return k==2?hero:v;};
  auto words=compose(r,actor);
  assert(words[3]==hero && words[4]==42 && words[5]==1 && words[12]==3);
  r.layout=11;
  words=compose(r,actor);
  assert(words[3]==42 && words[4]==hero && words[5]==3 && words[12]==1);
  r.layout=7;
  words=compose(r,actor);
  assert(words[5]==2 && words[6]==hero && words[12]==2 && words[13]==42);
  assert(compose(r,[](int,Word,Word){return Word(0);}).empty());
  std::puts("PASS binding, identity, replay, rollback, fallback, speaker layouts");
}
