"""Run from an x64 Visual Studio developer prompt. All native callbacks are test doubles."""
import subprocess
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
svc = (root / 'src/scripting/battle_ai_services.inl').read_text(encoding='utf8')


def section(start, end):
    a = svc.index(start)
    return svc[a:svc.index(end, a)]


head = r'''
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <mutex>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <cassert>
#include "src/scripting/battle_ai_planner.h"
std::uint64_t battle_session_id = 555;
std::atomic_bool ai_battle_tactics_enabled{true};
#include "src/scripting/battle_ai_journal.inl"
struct AiBattleUnit {
  void *object = nullptr, *model = nullptr;
  AiBattlePoint position;
  std::int64_t strength = 0;
  std::uint32_t soldiers = 0;
  int morale = 0;
  // 상태 이상(모델 +0x230 기록): 종류(혼란 7, 나머지 번호는 기록으로 확인 중)와 남은 기간. 0 이면 없음.
  int status = 0, status_days = 0;
  // 이동 못 하는 상태(혼란 7, 12-10 화면 확인). 상태마다 막히는 행동이 달라 확인된 것만 판단에 쓴다.
  bool stuck() const { return status == 7; }
  int movement = 1;
  std::uint8_t number = 0, side = 0;
  // 병종 번호(효과 159 의 번호): 1~4 보병, 5~8 기병, 9~12 궁, 13~16 배.
  std::uint8_t troop = 0;
  bool commander = false, automatic = false, guarding = false, mobile = false;
  AiBattlePoint guard_position;
};
struct AiBattleRegion {
  void *building = nullptr;
  AiBattlePoint center;
  std::uint8_t side = 0, kind = 0;
  int core_radius = 0, intercept_radius = 0;
};
struct AiBattleRoutes {
  struct Node { int cost = INT32_MAX, steps = INT32_MAX, terrain = -1; };
  std::unordered_map<int, Node> nodes;
  bool ready = false;
  int value(int index, bool steps) const {
    const auto it = nodes.find(index);
    return it == nodes.end() ? INT32_MAX : steps ? it->second.steps : it->second.cost;
  }
};
'''
head += section('struct AiBattleRole', 'void *ai_battle_pack_target')
head += r'''
struct AiBattlePost {
  void *unit = nullptr, *model = nullptr, *guard = nullptr, *leader = nullptr;
  int day = -1, depth = -1, cell = -1, center = -1;
};
struct AiBattleMap {
  s8::battle_compare::ThreatMap threats;
  std::uint64_t trace_id = 0;
  void *root = nullptr, *context = nullptr, *brain = nullptr, *actor = nullptr;
  std::array<AiBattleUnit, 60> units{};
  std::array<AiBattleRegion, 10> regions{};
  std::size_t unit_count = 0, region_count = 0;
  std::uint8_t side = 0;
  bool automatic = false, defender = false, full_sight = false;
  AiBattleGeometry *geometry = nullptr;
  std::array<AiBattleRoutes, 60> routes;
  AiBattleRoutes guard_routes;
  std::vector<int> front_owner;
  bool joining = false, move_requested = false, retry_move = false;
  std::array<AiBattleRoutes, 10> region_routes;
  std::array<AiBattleRoutes, 60> held_routes;

  const AiBattleUnit *find(void *object) const {
    for (std::size_t index = 0; index < unit_count; ++index)
      if (units[index].object == object)
        return &units[index];
    return nullptr;
  }

};

std::array<AiBattlePost,60> ai_battle_posts{};
std::array<AiBattleRole,60> ai_battle_roles{};
s8::battle_compare::ArrivalRoster ai_defense_roster{};
bool ai_battle_is_cavalry(const AiBattleUnit&v){return v.troop==6;}
#include "src/scripting/battle_ai_observer.inl"
'''
head = head.replace('retry_move = false;', 'retry_move = false, dispersing = false;')
head = head.replace('  const AiBattleUnit *find', '''
  AiBattleRoutes trace(const AiBattleUnit&,AiBattlePoint,int,bool,const AiBattleRoutes*,bool=false,bool=false) const {return guard_routes;}
  std::array<int,60> attack_priority{};
  int relief_cell = -1;
  const wchar_t *relief_reason = L"no_role";
  int relief_depth = 0, defense_core = 0, rally_cell = -1;
  std::array<int,60> counter_cell_plus_one{};
  bool fire_attempted = false;
  mutable int fire_grid = 0;
  const AiBattleUnit *blocked_strike = nullptr;
  bool infantry_flank = false;
  int ranged_reach = -1;
  bool attack_attempted=false, blocked_for_safety=false, no_firing_position=false;
  std::array<int,100> depth{};
  int approach(const AiBattleRoutes&, AiBattlePoint p,bool)const{
    if (p.x>=0 && p.x<10 && p.y>=0 && p.y<10 && depth[p.x*10+p.y]) return depth[p.x*10+p.y];
    return p.x==6&&p.y==6?4:1;
  }
  const AiBattleUnit *find''')
head += r'''
#include <intrin.h>
AiBattleMap *ai_battle_map;

s8::battle_compare::MultiHits ai_multi_hits;
s8::battle_compare::ReliefBook ai_battle_relief_book;
s8::battle_compare::RaidPlan ai_raid_plan;
std::array<bool,60> tactic_area_casters{};
std::uint64_t tactic_area_session=battle_session_id;
std::uintptr_t native_ui_module=0;
template<class T> T native_field(void *p,int offset){T v; std::memcpy(&v,static_cast<std::byte*>(p)+offset,sizeof(v));return v;}
int ai_battle_distance(AiBattlePoint a,AiBattlePoint b){return s8::battle_compare::distance(a,b);}
bool ai_battle_within(const AiBattleMap &m,int i,int j,int limit){return ai_battle_distance(m.geometry->cells[i].point,m.geometry->cells[j].point)<=limit;}
int test_bow=-1;
bool ai_battle_is_archer(const AiBattleUnit&u){return u.number==11 || u.number==test_bow;}
bool ai_battle_is_infantry(const AiBattleUnit&u){return (u.troop<13 || u.troop>16)&&!ai_battle_is_archer(u)&&!ai_battle_is_cavalry(u);}
int shot_range=2;
int ai_battle_current_range(void*){return shot_range;}
int fire=-1;
void log_trait(const wchar_t*) {}
'''
head += section('int ai_battle_terrain(const AiBattleMap &map, int cell) {',
    'bool ai_battle_crosses_bank(const AiBattleMap &map, int from, int to) {')
head += section('bool ai_battle_cell_burning(const AiBattleMap &map, int cell) {',
    '// 전선 칸에서 이 걸음 수').replace('bool ai_battle_cell_burning(', 'bool tile_burning(')
head += r'''
bool ai_battle_cell_burning(const AiBattleMap&m,int i){return fire==-2 ? tile_burning(m,i) : (i>=0&&i==fire);}
void ai_battle_trace(const AiBattleMap&,const std::wstring&){}
void ai_battle_diag(const std::wstring&){}
std::wstring ai_battle_xy(AiBattlePoint){return {};}
int calls=0; bool accept_move=true;
AiBattlePoint forwarded{};
std::uint64_t send_move(void*,const AiBattlePoint *p){++calls;forwarded=*p;if(accept_move)static_cast<std::byte*>(ai_battle_map->brain)[0x4F0]=std::byte{1};return accept_move;}
struct Hook { decltype(&send_move) original = send_move; } ai_battle_move_hook;
'''
head += section('struct AiBattleMoveTable {','AiBattleMoveTable ai_battle_move_table(')
head += r'''
std::array<std::byte,600> entries{};
AiBattleMoveTable ai_battle_move_table(void*,void*){return {entries.data(),10,10,60};}
int ai_battle_native_reach(void*,void*,AiBattlePoint p){return ai_battle_move_table(nullptr,nullptr).reach(p);}
'''
head += r'''
#include <optional>
template<class T> std::optional<T> read_native(const void *ptr){ T value{}; memcpy(&value,ptr,sizeof(T)); return value; }
int shots=0; void*victim=nullptr; bool allow_shot=true;
std::uint64_t shoot(void* plan,void* target){
 ++shots;victim=target;
 assert(plan==static_cast<std::byte*>(ai_battle_map->brain)+0x278);
 if(allow_shot)static_cast<std::byte*>(ai_battle_map->brain)[0x4f0]=std::byte(2);
 return allow_shot;
}
'''
head += section('int ai_battle_attack_list(', 'std::uint64_t ai_battle_think(').replace('native_ui_module + 0x1489920',
    '&shoot')
head += 'bool ai_raid_member(const AiBattleUnit&,int);\n'
head += 'bool ai_guard_duty(const AiBattleUnit&,const AiBattleRegion&,int);\n'
head += section('constexpr int ai_battle_front_strike_reach','bool ai_battle_front(')
head += r'''
std::vector<void*> ai_battle_stranded_units;
bool ai_battle_crosses_bank(const AiBattleMap&,int,int){return false;}
bool ai_battle_engaged(const AiBattleMap&,const AiBattleUnit&,const AiBattleRegion&){return false;}
'''
head += next(line for line in svc.splitlines() if line.startswith('struct AiBattleChoke ')) + '\n'
head += section('std::vector<AiBattleChoke> ai_battle_crossings(', '\n}') + '\n}\n'
head += section('bool ai_raid_member(', 'void reset_ai_battle_runtime()')
head += section('battle_journal::plan::Identity ai_identity(', 'std::uint64_t ai_battle_role(void *context) {')
head += section('std::uint64_t ai_battle_move(void *mover, const AiBattlePoint *destination) {',
    '// 시험용 부대 이동 명령')
head += r'''
int run_idle(AiBattleMap &map, const AiBattleUnit *actor, void *brain, int result) {
  static_cast<std::byte*>(brain)[0x4F0]=std::byte(result);
'''
head += section('  // PK can skip its movement callback',
    '  if (battle_journal::decision)\n    battle_journal::record(L"action"')
head += r'''
  return result;
}
int main(){
 using namespace battle_journal;
 AiBattleMap m; AiBattleGeometry geo; std::array<std::byte,6400> tiles{}, brain{};
 geo.source.tiles=tiles.data(); geo.source.width=geo.source.height=10;geo.cells.resize(100);
 for(int i=0;i<100;++i) geo.cells[i].point={i/10,i%10};
 m.root=m.brain=brain.data();brain[0x28]=std::byte(2);
 m.geometry=&geo; m.side=1; m.defender=true; m.unit_count=7;ai_battle_map=&m;
 m.front_owner.resize(100);m.guard_routes.ready=true;
 m.guard_routes.nodes[38].cost=42;m.guard_routes.nodes[37].cost=28;
 int nums[]={11,12,13,14,15,1,2};
 int troops[]={15000,5486,9500,6650,9499,22208,10000};
 int loc[]={38,54,55,43,34,53,33};
 int post[]={45,54,24,65,64};
 for(int i=0;i<7;++i){
   auto &u=m.units[i];u.object=u.model=&u;u.automatic=true;u.number=static_cast<unsigned char>(nums[i]);
   u.position=geo.cells[loc[i]].point;u.side=i<5;u.soldiers=troops[i];u.strength=troops[i];u.movement=60;
   if(i<5){
     auto &r=ai_battle_roles[nums[i]-1];r.unit=r.model=&u;r.day=2;r.guard=&m;r.fronting=true;
     r.front=geo.cells[post[i]].point;r.day_position=(i>=3 ? geo.cells[post[i]].point : u.position);
     ai_battle_posts[nums[i]-1]={&u,&u,&m,&m.units[1],2,3,post[i],54};m.front_owner[post[i]]=nums[i];
   }
 }
 auto &u=m.units[0];m.actor=&u;
 const auto roles=ai_battle_roles;
 const auto posts=ai_battle_posts;
 const auto owners=m.front_owner;
 tactic_area_casters[0]=tactic_area_casters[1]=true;
 for(int trial=0;trial<8;++trial){
   ++battle_session_id; reset(); tactic_area_session=battle_session_id; calls=0;fire=-1;
   ai_battle_roles=roles;ai_battle_posts=posts;m.front_owner=owners;u.position={3,8};
   current().area[1]={&m.units[5],7,5};current().area[2]={&m.units[6],12,10};
   entries.fill(std::byte{});entries[45*6+4]=std::byte(42);entries[44*6+4]=std::byte(56);
   accept_move=trial!=3;
   if(trial==1 || trial==2)fire=45;
   if(trial==1)entries[37*6+4]=std::byte(14);
   if(trial==4)tactic_area_session=0;
   if(trial==5) {m.units[1].position={9,9};ai_battle_roles[11].day_position={9,9};}
   if(trial>=6) {
     m.units[1].position={5,4};m.units[4].position={3,7};
     ai_battle_roles[14].day_position={3,7};m.units[4].soldiers=10500;
     ai_battle_posts[10].cell=44;ai_battle_posts[12].cell=34;
     m.front_owner[45]=m.front_owner[24]=0;m.front_owner[44]=11;m.front_owner[34]=13;
     if(trial==6){
       m.actor=&m.units[3];m.units[3].position={6,5};m.units[3].soldiers=8500;
       m.units[1].soldiers=7144;m.unit_count=6;
     }else{
       m.actor=&m.units[4];m.units[3].position={4,3};m.units[3].soldiers=6650;
       m.units[1].soldiers=5486;m.unit_count=7;entries[64*6+4]=std::byte(56);
     }
   }
   auto &actor=*m.find(m.actor);
   {Observation obs(m,actor,2);obs.begin_turn();obs.begin_role();
    if(trial<6){
     obs.planned=true;obs.board.partner=12;obs.board.anchor={5,4};
     obs.alternative={plan::Task::regroup,{4,5},0,42};obs.applied({4,4},&m);
     record(L"spacing_applied",[](auto &o){o<<L" unit=11 from=4,4 to=4,5";});
    }
    const auto request=trial==7?AiBattlePoint{3,4}:trial==6?AiBattlePoint{4,3}:AiBattlePoint{4,4};
    auto result=ai_battle_move(brain.data()+0xB8,&request);
    assert(calls<=1);
    if(trial==0||trial==5)assert(result&&calls==1&&plan::same(forwarded,{4,5}));
    if(trial==1)assert(result&&calls==1&&plan::same(forwarded,{3,7}));
    if(trial==2||trial==3){
      assert(!result&&calls==(trial==3)&&!m.front_owner[45]&&!ai_battle_posts[10].unit);
      assert(ai_battle_roles[10].rejected_post==45&&ai_battle_roles[10].rejected_day==2);
      assert(!ai_battle_move(brain.data()+0xB8,&request)&&calls==(trial==3));
    }
    if(trial==4)assert(result&&calls==1&&plan::same(forwarded,{4,4}));
    if(trial==6)assert(!result&&!calls);
    if(trial==7)assert(result&&calls==1&&plan::same(forwarded,{6,4}));
    if(result)m.units[trial==7?4:0].position=forwarded;
   }
   {Observation obs(m,actor,2);obs.begin_turn();assert(!state.pending[actor.number].id);}
 }
 // Exact 23868 final redirection, including an unobserved caster.
 m.actor=&u; m.unit_count=7; m.threats.width=m.threats.height=10;
 plan::Threat charge{{},{5,4},1,10,1,8};
 for(int k:{44,45,54,55,56,64,65}) charge.cells.words[k/64]|=1ull<<(k%64);
 m.threats.casts.push_back(charge);
 for(int trial=0; trial<4; ++trial) {
   ++battle_session_id;reset();calls=0;fire=trial==3 ? 38:-1;accept_move=true;
   tactic_area_session=trial==0 ? battle_session_id:0;
   ai_battle_roles=roles;ai_battle_posts=posts;m.front_owner=owners;
   u.position={3,8};m.units[1].position={5,4}; m.units[2].position={5,5};
   m.units[3].position={6,5};m.units[4].position={2,5};
   m.units[1].soldiers=5870;m.units[2].soldiers=7724;m.units[3].soldiers=7361;
   entries.fill(std::byte{});entries[45*6+4]=std::byte(42);entries[44*6+4]=std::byte(56);
   if(trial==2)entries[36*6+4]=std::byte(28);
   const AiBattlePoint request{4,4};
   auto result=ai_battle_move(brain.data()+0xB8,&request);
   if(trial<2)assert(!result&&!calls);
   if(trial==2)assert(result&&calls==1&&plan::same(forwarded,{3,6}));
   if(trial==3)assert(result&&calls==1);
 }
 // 33380-29820421. Two calls in the same day, no journal.
 ++battle_session_id; reset(); calls=0; fire=-1; accept_move=true;
 ai_battle_roles={};ai_battle_posts={};m.front_owner.assign(100,0);
 m.actor=&m.units[1];
 m.units[0].position={3,8}; m.units[1].position={4,5}; m.units[2].position={5,5};
 m.units[3].position={6,5};m.units[4].position={3,7};
 m.threats.casts.front().origin={5,3};
 m.threats.index_casts();
 const AiBattlePoint attempt{5,4};
 assert(!ai_battle_move(brain.data()+0xB8,&attempt)&&calls==0);
 m.units[1].position={6,4}; m.actor=&m.units[3];
 // A different attack makes holding just as risky as advancing.
 auto tied=charge; tied.caster=2;tied.tactic=12;tied.aim={5,5};tied.origin={5,2};
 m.threats.casts.push_back(tied);
 // Equalize caster count on both positions so only the remembered aim breaks the tie.
 auto same_caster=tied;same_caster.caster=1;same_caster.tactic=7;
 m.threats.casts.push_back(same_caster);m.threats.index_casts();
 auto board=ai_battle_spacing_board(m,m.units[3],2);
 assert(board.avoided.size()==1);
 assert(m.threats.evaluate_at(board,attempt).repeat.count==3);
 assert(!ai_battle_move(brain.data()+0xB8,&attempt)&&calls==0);
 assert(ai_battle_spacing_board(m,m.units[3],3).avoided.empty());
 auto oldmodel=m.units[5].model;m.units[5].model=&m;
 assert(ai_battle_spacing_board(m,m.units[3],2).avoided.empty());
 m.units[5].model=oldmodel;
 ++battle_session_id;
 assert(ai_battle_spacing_board(m,m.units[3],2).avoided.empty());
 assert(ai_battle_move(brain.data()+0xB8,&attempt)&&calls==1);
 // Run 25356: unit 12 was moving into a three-hit footprint even though
 // holding was already a three-hit. An available lateral cell must win.
 ++battle_session_id;reset();calls=0;fire=-1;ai_battle_roles={};ai_battle_posts={};
 auto &twelve=m.units[1];m.actor=&twelve;twelve.position={4,5};
 auto &r=ai_battle_roles[11];r.unit=r.model=&twelve;r.fronting=true;r.front={5,4};
 r.day=2;r.day_position=twelve.position; m.units[5].position={5,3};
 m.units[2].position={5,5};m.units[3].position={6,5};
 m.threats.casts={tied};m.threats.index_casts();
 entries.fill(std::byte{});entries[54*6+4]=std::byte(44);entries[36*6+4]=std::byte(14);
 entries[34*6+4]=std::byte(28);
 auto now=ai_battle_spacing_board(m,twelve,2);
 assert(m.threats.evaluate_at(now,twelve.position).hits()==3);
 assert(m.threats.evaluate_at(now,attempt).hits()==3);
 assert(ai_battle_move(brain.data()+0xB8,&attempt)&&calls==1&&plan::same(forwarded,{3,4}));
 // Unit 13 stays on the post with no ordinary move, observer disabled.
 ++battle_session_id;reset();calls=0;ai_battle_roles={};
 auto &thirteen=m.units[2];m.actor=&thirteen;twelve.position={5,4};
 auto &idle=ai_battle_roles[12];idle.unit=idle.model=&thirteen;idle.fronting=true;
 idle.front=idle.day_position=thirteen.position;idle.day=2;
 entries.fill(std::byte{});entries[57*6+4]=std::byte(28);
 AiBattlePoint escape{};
 assert(ai_battle_idle_spread(m,thirteen,2,escape)&&plan::same(escape,{5,7}));
 m.move_requested=m.joining=false;
 assert(run_idle(m,&thirteen,brain.data(),1)==1 && calls==0);
 ai_battle_tactics_enabled=false;
 assert(run_idle(m,&thirteen,brain.data(),2)==2 && calls==0);
 ai_battle_tactics_enabled=true;
 // An already selected infantry attack must survive even when a safer post exists.
 assert(run_idle(m,&thirteen,brain.data(),2)==2 && calls==0);
 assert(run_idle(m,&thirteen,brain.data(),6)==1 && calls==1 && plan::same(forwarded,{5,7}));
 assert(!m.retry_move && !m.dispersing && idle.priority_day==2);
 m.move_requested=false;
 assert(run_idle(m,&thirteen,brain.data(),6)==6 && calls==1);
 idle.priority_day=-1;accept_move=false;
 assert(run_idle(m,&thirteen,brain.data(),6)==6 && calls==2 && !m.retry_move && !m.dispersing);
 m.move_requested=false;
 assert(run_idle(m,&thirteen,brain.data(),6)==6 && calls==2);
 m.front_owner[57]=12;assert(!ai_battle_idle_spread(m,thirteen,2,escape));m.front_owner[57]=0;
 fire=57;assert(!ai_battle_idle_spread(m,thirteen,2,escape));fire=-1;
 idle.chase=&u;assert(!ai_battle_idle_spread(m,thirteen,2,escape));idle.chase=nullptr;
 entries[57*6+2]=std::byte(1);assert(!ai_battle_idle_spread(m,thirteen,2,escape));
 // 31796. Guard block for unit 13; moving from 5,5 to 6,6 would
 // abandon the core. The same native table contains a legal escape.
 ++battle_session_id;reset();calls=0;fire=-1;accept_move=true;ai_battle_roles={};ai_battle_posts={};
 m.blocked_for_safety=m.attack_attempted=m.move_requested=false;
 m.front_owner.assign(100,0); m.regions[0].building=&m;m.regions[0].side=1;
 m.regions[0].center={4,6};m.regions[0].core_radius=2;m.region_count=1;
 int guardloc[]={38,45,55,65,37,91,90};
 for(int i=0;i<7;++i)m.units[i].position=geo.cells[guardloc[i]].point;
 m.actor=&thirteen;idle.unit=idle.model=&thirteen;idle.hold=true;idle.day=2;idle.guard=&m;idle.day_position={5,5};
 entries.fill(std::byte{});entries[66*6+4]=std::byte(15);entries[57*6+4]=std::byte(28);
 plan::Threat sweep{{},{5,5},1,23,3,4,false,{5,4},56,true};
 for(int k:{45,55,56,65})sweep.cells.words[k/64]|=1ull<<(k%64);
 m.threats.casts={sweep};m.threats.index_casts();
 const AiBattlePoint outside{6,6};
 assert(ai_battle_move(brain.data()+0xb8,&outside)&&calls==1&&plan::same(forwarded,{5,7}));
 assert(idle.hold&&!idle.fronting&&idle.approved_day==2&&idle.guard_attempt==2);
 assert(!ai_battle_idle_spread(m,thirteen,2,escape));
 idle.guard_attempt=idle.approved_day=-1;m.move_requested=false;
 assert(run_idle(m,&thirteen,brain.data(),6)==1&&calls==2&&plan::same(forwarded,{5,7}));
 idle.priority_day=idle.guard_attempt=idle.approved_day=-1;
 m.front_owner[57]=12;
 assert(!ai_battle_move(brain.data()+0xb8,&outside)&&calls==2);
 m.front_owner[57]=0;
 // Unit 14: the latest snapshot may miss the actual origin. A three-unit
 // cluster still triggers an in-core search; no invented caster is recorded.
 auto &fourteen=m.units[3];m.actor=&fourteen;auto &g=ai_battle_roles[13];
 g.unit=g.model=&fourteen;g.hold=true;g.guard=&m;g.day=2;g.day_position=fourteen.position={3,6};
 m.threats.casts[0].cells={};m.threats.index_casts();entries[65*6+4]=std::byte(42);
 const AiBattlePoint crowded{6,5};
 assert(ai_battle_move(brain.data()+0xb8,&crowded)&&calls==3&&plan::same(forwarded,{5,7}));
 m.actor=&thirteen;g={};
 // Guard cover: a reachable adjacent helper can restore local parity.
 m.threats={};idle.can_cover=true;twelve.position={4,5};twelve.strength=100;
 thirteen.position=idle.day_position={6,4};thirteen.strength=100;
 m.units[5].position={4,4};m.units[5].strength=160;
 m.units[3].position={8,8};m.units[4].position={8,7};u.position={8,6};
 entries.fill(std::byte{});entries[55*6+4]=std::byte(28);
 assert(ai_battle_idle_spread(m,thirteen,2,escape)&&plan::same(escape,{5,5}));
 assert(idle.covered==&twelve);
 idle.can_cover=false;assert(!ai_battle_idle_spread(m,thirteen,2,escape));
 // Ranked targets can be move-only. Only current-cell members may be sent.
 ai_battle_roles={};m.actor=&u;u.position={1,1};m.move_requested=false;
 auto &bow=ai_battle_roles[10];bow.unit=bow.model=&u;bow.day=2;bow.day_position=u.position;bow.fronting=true;
 alignas(8) std::array<std::byte,128> targetobj{},targetmodel{};
 auto &hostile=m.units[6];hostile.object=targetobj.data();hostile.model=targetmodel.data();hostile.position={2,1};
 auto put=[&](auto &buf,int off,auto value){memcpy(buf.data()+off,&value,sizeof(value));};
 put(targetobj,8,hostile.model);put(targetmodel,0x48,hostile.position);put(brain,8,u.object);
 void*targets[]={hostile.object};
 auto list=[&](int offset,int count){put(brain,offset,targets+0);put(brain,offset+8,targets+count);put(brain,offset+16,targets+1);};
 list(0x2a8,0);list(0x2c0,1);m.attack_priority[hostile.number-1]=603;
 m.blocked_for_safety=true;
 assert(run_idle(m,&u,brain.data(),6)==6 && !shots);
 list(0x2a8,1);
 assert(run_idle(m,&u,brain.data(),6)==2 && shots==1 && victim==hostile.object);
 assert(run_idle(m,&u,brain.data(),6)==6 && shots==1);
 m.attack_attempted=false;allow_shot=false;
 assert(run_idle(m,&u,brain.data(),6)==6 && shots==2);
 m.attack_attempted=false;allow_shot=true;brain[0x4f0]=std::byte{};
 assert(!ai_battle_move(brain.data()+0xb8,&outside)&&shots==3&&calls==3&&brain[0x4f0]==std::byte(2));
 // Run 1236 decisions 15/17: a ranked move-only attack on the
 // much stronger commander survives the spread pass. A safer adjacent
 // alternative beats the requested strike, never an unrelated back step.
 ++battle_session_id;reset();calls=shots=0;fire=-1;ai_battle_roles={};ai_battle_posts={};
 m.attack_attempted=m.blocked_for_safety=m.move_requested=m.joining=false;
 m.front_owner.assign(100,0);m.actor=&fourteen;put(brain,8,fourteen.object);
 brain[0x4f0]=std::byte{};fourteen.position={2,5};
 g.unit=g.model=&fourteen;g.fronting=true;g.day=2;g.day_position=fourteen.position;g.front={5,5};
 hostile.position={5,4};hostile.strength=157499;fourteen.strength=12000;
 put(targetmodel,0x48,hostile.position);list(0x2a8,0);list(0x2c0,1);
 geo.cells[54].neighbors={44,55,53,43,64,63};
 u.position={2,7};twelve.position={3,5};thirteen.position={7,8};
 m.units[4].position={8,7};m.units[5].position={8,8};
 entries.fill(std::byte{});entries[44*6+4]=std::byte(24);entries[55*6+4]=std::byte(38);
 m.threats={};m.threats.width=m.threats.height=10;
 plan::Threat pair{{},{4,4},2,10,1,1,false,{5,4},0,false};
 for(int k:{35,44})pair.cells.words[0]|=1ull<<k;
 m.threats.casts={pair};m.threats.index_casts();
 const AiBattlePoint attack{4,4};
 // Fresh defenders in a three-unit footprint can split on their
 // first activation, without having to be hit once to learn a pair.
 {
   auto cluster=pair;cluster.aim={2,5};
   for(int k:{25,27})cluster.cells.words[0]|=1ull<<k;
   m.threats.casts={cluster};m.threats.index_casts();
   const auto position=fourteen.position;fourteen.position=g.day_position={3,6};
   m.threats.casts[0].cells.words[0]|=1ull<<36;m.threats.index_casts();
   m.threats.casts[0].aim={3,5};
   const auto priorities=m.attack_priority;m.attack_priority={};
   assert(ai_split_survivors(m,fourteen,2)<0);
   ai_defense_roster.day=1;ai_defense_roster.begin(2,false);
   ai_defense_roster.observe({14,fourteen.object,fourteen.model});ai_defense_roster.day=2;
   assert(ai_split_survivors(m,fourteen,2)==55);
   fire=55;assert(ai_split_survivors(m,fourteen,2)<0);fire=-1;
   // 30764 #13. The first activation can be too late, blocked, or
   // already spent. Keep the next day even without an area forecast.
   ai_defense_roster.begin(3,false);ai_defense_roster.day=3;g.day=3;
   m.threats.casts.clear();m.threats.index_casts();
   const auto pos=u.position;u.position={3,7};
   g.fronting=false;g.target=hostile.object;g.destination={5,5};
   fourteen.status=7;assert(ai_split_survivors(m,fourteen,3)<0);fourteen.status=0;
   assert(ai_split_survivors(m,fourteen,3)==55);
   m.attack_priority=priorities;list(0x2a8,1);
   assert(ai_split_survivors(m,fourteen,3)<0);
   list(0x2a8,0);
   // With no viable attack left, a ranked name must not freeze the unit.
   const auto old=hostile.position;hostile.position={9,9};
   assert(ai_split_survivors(m,fourteen,3)==55);
   hostile.position=old;m.attack_priority={};
   entries[44*6+4]=entries[55*6+4]=std::byte{};
   entries[12*6+4]=std::byte(14);
   assert(ai_split_survivors(m,fourteen,3)==12);
   fire=12;assert(ai_split_survivors(m,fourteen,3)<0);fire=-1;
   entries[12*6+4]=std::byte{};
   entries[44*6+4]=std::byte(24);entries[55*6+4]=std::byte(38);
   brain[0x28]=std::byte(3);
   assert(run_idle(m,&fourteen,brain.data(),6)==1 && calls==1 && plan::same(forwarded,{5,5}));
   assert(run_idle(m,&fourteen,brain.data(),6)==6 && calls==1);
   brain[0x28]=std::byte(2);brain[0x4f0]=std::byte{};
   u.position=pos;calls=0;m.move_requested=false;
   g.approved_day=g.priority_day=-1;g.target=nullptr;g.fronting=true;g.day=2;
   ai_defense_roster={};m.attack_priority=priorities;
   fourteen.position=g.day_position=position;m.threats.casts={pair};m.threats.index_casts();
 }
 // A stalled post must be replaced using this unit's own movement table.
 {
   AiBattleRegion fort{&m,{3,5},1,1,5,12};
   const auto old=hostile.position;hostile.position={9,9};
   const auto saved=twelve;const auto routes=m.guard_routes;
   twelve.guarding=true;twelve.guard_position=fort.center;
   m.guard_routes.nodes[35]={10,1,2};m.guard_routes.nodes[55]={38,2,2};m.guard_routes.nodes[44]={24,2,2};
   {
     const auto roles_before=ai_battle_roles;
     ai_battle_roles={};
     auto &lead=ai_battle_roles[13];lead.unit=fourteen.object;lead.model=fourteen.model;lead.guard=&m;
     m.guard_routes.nodes[25]={10,1,2};
     const auto line=[&](){plan::LinePower p{};ai_local_line(m,fort,2,p);return p;};
     assert(line().local_percent()==100);
     lead.approved_day=2;lead.approved_from=fourteen.position;lead.approved_to={1,4};
     assert(line().local_percent()==0);
     lead.approved_day=-1;fire=35;assert(line().local_percent()==0);fire=-1;
     lead.guard=&fort;assert(line().available==twelve.strength && !line().supported);
     ai_battle_roles=roles_before;
   }
   auto pick=[&](int retired=-1){return ai_rally_slot(m,fourteen,fort,2,73,retired,5,true);};
   assert(pick().cell==55 && pick().anchor==12 && pick(44).cost==38);
   assert(pick(55).cell<0);
   fire=55;assert(pick(44).cell<0);fire=-1;
   m.front_owner[55]=13;assert(pick().cell<0);m.front_owner[55]=0;
   entries[55*6+4]=std::byte{};assert(pick().cell<0);entries[55*6+4]=std::byte(38);
   {
     const auto old_role=g;const auto old_region=m.regions[0];const auto count=m.region_count;
     m.regions[0]=fort;m.region_count=1;g.guard=&m;
     m.automatic=m.joining=true;m.defense_core=5;m.depth[25]=7;m.depth[55]=2;m.depth[44]=6;
     assert(ai_return_step(m,fourteen,2,-1,L"core")==55);
     assert(ai_return_step(m,fourteen,2,44,L"post")==55);
     assert(ai_return_step(m,fourteen,2,55,L"post")<0);
     fire=55;assert(ai_return_step(m,fourteen,2,-1,L"core")<0);fire=-1;
     m.front_owner[55]=11;assert(ai_return_step(m,fourteen,2,-1,L"core")<0);m.front_owner[55]=0;
     list(0x2a8,1);assert(ai_return_step(m,fourteen,2,-1,L"core")<0);list(0x2a8,0);
     m.automatic=m.joining=false;m.defense_core=0;m.depth={};
     g=old_role;m.region_count=count;m.regions[0]=old_region;
   }
   twelve.guarding=false;assert(pick().cell<0 && pick(44).cell==55);
   hostile.position=old;twelve=saved;m.guard_routes=routes;
 }
 // #55. A weak commander can leave the single-target footprint
 // instead of charging the stronger target or standing still.
 {
   const auto original=fourteen.soldiers;const auto strength=fourteen.strength;
   m.automatic=true;
   fourteen.commander=true;fourteen.soldiers=900;g.fronting=false;g.target=hostile.object;
   m.defense_core=5;entries[14*6+4]=std::byte(14);
   plan::SingleRange one{{},{5,4},2,13,3,10,true,false};
   one.aims.words[0]|=1ull<<25;m.threats.singles={one};
   auto retreat=ai_command_choice(m,fourteen,2);
   assert(retreat.cell==14 && !retreat.target);
   fire=14;assert(ai_command_choice(m,fourteen,2).cell==25);fire=-1;
   // 32056 #54. Four hypothetical posts cannot veto a confirmed safe retreat.
   auto projected=pair;projected.aim={1,4};projected.cells.words.fill(0);
   for(int k:{14,15,16,17,18}) projected.cells.words[0]|=1ull<<k;
   int slot=15;
   for(int i:{0,1,2,4}) {
     auto &v=m.units[i];
     ai_battle_posts[v.number-1]={v.object,v.model,&m,v.object,2,2,slot,slot};
     ++slot;
   }
   m.threats.casts={pair,projected};m.threats.index_casts();
   auto forecast=ai_battle_spacing_board(m,fourteen,2);
   assert(m.threats.evaluate_at(forecast,{1,4}).hits()==5);
   assert(m.threats.evaluate_at(forecast,{1,4},true).hits()==0);
   auto &approved=ai_battle_roles[11];const auto saved=approved;
   approved.unit=twelve.object;approved.model=twelve.model;
   approved.approved_day=2;approved.approved_from=twelve.position;approved.approved_to={1,5};
   auto committed=ai_battle_spacing_board(m,fourteen,2);committed.keep_confirmed_positions();
   assert(m.threats.evaluate_at(committed,{1,4}).shared());
   approved=saved;
   assert(ai_battle_move(brain.data()+0xb8,&attack)&&calls==1&&plan::same(forwarded,{1,4}));
   ai_battle_posts={};m.threats.casts={pair};m.threats.index_casts();
   g.approved_day=-1;m.move_requested=false;calls=0;brain[0x4f0]=std::byte{};
   // 29864 #39. The commander is re-forming without a target and would
   // walk into the attack ranges of multiple enemies. Recheck even on idle.
   g.target=nullptr;g.fronting=true;fourteen.soldiers=1053;
   ai_defense_roster.observe({14,fourteen.object,fourteen.model},12500);
   m.rally_cell=55;
   assert(ai_battle_move(brain.data()+0xb8,&g.front) && calls==1 && plan::same(forwarded,{1,4}));
   g.approved_day=-1;calls=0;m.move_requested=false;brain[0x4f0]=std::byte{};
   fourteen.soldiers=2500;g.priority_day=-1;
   assert(run_idle(m,&fourteen,brain.data(),6)==1 && calls==1 && plan::same(forwarded,{1,4}));
   assert(run_idle(m,&fourteen,brain.data(),6)==6 && calls==1);
   g.approved_day=g.priority_day=-1;calls=0;m.move_requested=false;brain[0x4f0]=std::byte{};
   // Even without a single-target forecast, already-in-range attacks
   // must not turn a safe hold into a dangerous charge.
   m.threats.singles.clear();entries[14*6+4]=std::byte{};
   assert(!ai_battle_move(brain.data()+0xb8,&attack) && !calls);
   m.move_requested=false;m.rally_cell=-1;ai_defense_roster={};
   // A healthy commander is checked after an ordinary formation redirect.
   // Two attack sources, not three: the bow and its tactic share a caster.
   fourteen.soldiers=original;
   const auto far_pos=m.units[5].position;m.units[5].position={6,5};
   auto aimed=one;aimed.aims.words.fill(0);aimed.aims.words[0]|=1ull<<55;
   m.threats.singles={aimed};
   AiCommandPressure pressure;pressure.collect(m,fourteen);
   assert(pressure.count(m,{5,5})==2 && !pressure.count(m,{2,5}));
   assert(ai_command_choice(m,fourteen,2,&g.front).cell==25);
   assert(!ai_battle_move(brain.data()+0xb8,&g.front) && calls==0);
   m.move_requested=false;m.units[5].position=far_pos;
   assert(ai_command_choice(m,fourteen,2,&g.front).cell<0);
   g.target=hostile.object;g.fronting=false;
   entries[14*6+4]=std::byte(14);m.threats.singles={one};
   fourteen.soldiers=original;fourteen.strength=hostile.strength+1;
   auto counter=ai_command_choice(m,fourteen,2);
   assert(counter.cell==55&&counter.target==&hostile);
   list(0x2a8,1);assert(ai_command_choice(m,fourteen,2).cell<0);list(0x2a8,0);
   m.threats.singles.clear();m.defense_core=0;entries[14*6+4]=std::byte{};
   fourteen.commander=false;fourteen.strength=strength;g.fronting=true;g.target=nullptr;
 }
 // 18648 #16. Original target 2 has one unsafe and one unreachable
 // contact. Late target 1 is in the game's move list, with no role hint.
 {
   auto &other=m.units[5];const auto previous=other;
   const auto adj=geo.cells[32].neighbors;
   const auto scores=m.attack_priority;
   alignas(8) std::array<std::byte,128> obj{},model{};
   other.object=obj.data();other.model=model.data();other.position={3,2};
   put(obj,8,other.model);put(model,0x48,other.position);
   geo.cells[32].neighbors={31,-1,-1,-1,-1,-1};
   void *both[]={hostile.object,other.object};
   put(brain,0x2c0,both+0);put(brain,0x2c8,both+2);put(brain,0x2d0,both+2);
   m.attack_priority[other.number-1]=6336;
   m.attack_priority[hostile.number-1]=895;
   g.fronting=false;g.target=hostile.object;g.destination=attack;
   entries[55*6+4]=std::byte{};entries[31*6+4]=std::byte(20);
   auto late=ai_contact_step(m,fourteen,2,attack);
   assert(late.target==&other && late.cell==31 && !late.approach);
   entries[31*6+2]=std::byte(1);assert(ai_contact_step(m,fourteen,2,attack).target!=&other);
   entries[31*6+2]=std::byte{};
   m.defense_core=5;m.depth[31]=6;assert(ai_contact_step(m,fourteen,2,attack).target!=&other);
   m.depth[25]=6;
   assert(ai_contact_step(m,fourteen,2,attack).target!=&other);
   auto hit=pair;hit.aim={2,5};hit.cells.words[0]|=1ull<<25;
   m.threats.casts={hit,pair};m.threats.index_casts();
   late=ai_contact_step(m,fourteen,2,attack);
   assert(late.target==&other && late.cell==31 && late.escape);
   g.escape_day=1;assert(ai_contact_step(m,fourteen,2,attack).target!=&other);g.escape_day=-1;
   assert(ai_battle_move(brain.data()+0xb8,&attack)&&calls==1&&plan::same(forwarded,{3,1}));
   assert(g.pursuit_target==other.object && g.escape_day==2);
   m.threats.casts={pair};m.threats.index_casts();
   g.approved_day=g.pursuit_day=g.escape_day=-1;g.pursuit_target=g.pursuit_model=nullptr;
   calls=0;m.move_requested=false;brain[0x4f0]=std::byte{};
   g.fronting=true;g.target=nullptr;m.defense_core=0;m.depth={};
   other=previous;geo.cells[32].neighbors=adj;m.attack_priority=scores;list(0x2c0,1);
   entries[55*6+4]=std::byte(38);entries[31*6+4]=std::byte{};
 }
 // 18648 #42/43. Threat exists before the first actual hit, even
 // while the enemy still needs morale. Do not spend the direct shot
 // unless the same opponent is also reachable after repositioning.
 {
   const auto old_role=g;const auto old_entries=entries;
   const auto old_unit=fourteen;const auto old_priorities=m.attack_priority;
   const auto old_shots=shots;auto *old_victim=victim;
   test_bow=14;
   fourteen.position=g.day_position={3,4};g.fronting=true;g.target=nullptr;
   auto risk=pair;risk.aim={3,4};risk.conditional=true;risk.cells.words[0]|=1ull<<34;
   m.attack_priority[hostile.number-1]=920;
   m.threats.casts={risk};m.threats.index_casts();m.defense_core=5;
   list(0x2a8,1);entries.fill(std::byte{});entries[52*6+4]=std::byte(10);
   assert(ai_fire_and_spread(m,fourteen,2).cell==52);
   fire=52;assert(!ai_fire_and_spread(m,fourteen,2).target);fire=-1;
   list(0x2c0,0);assert(!ai_fire_and_spread(m,fourteen,2).target);list(0x2c0,1);
   m.front_owner[52]=11;assert(!ai_fire_and_spread(m,fourteen,2).target);m.front_owner[52]=0;
   fourteen.commander=true;assert(!ai_fire_and_spread(m,fourteen,2).target);fourteen.commander=false;
   m.threats.casts.clear();assert(!ai_fire_and_spread(m,fourteen,2).target);
   m.threats.casts={risk};m.threats.index_casts();
   accept_move=false;
   assert(!ai_battle_move(brain.data()+0xb8,&attack) && calls==1 && shots==old_shots+1);
   assert(victim==hostile.object && brain[0x4f0]==std::byte(2));
   m.move_requested=m.attack_attempted=false;accept_move=true;brain[0x4f0]=std::byte{};
   assert(ai_battle_move(brain.data()+0xb8,&attack) && calls==2 && plan::same(forwarded,{5,2}));
   fourteen.position=forwarded;
   assert(run_idle(m,&fourteen,brain.data(),6)==2 && shots==old_shots+2 && victim==hostile.object);
   assert(run_idle(m,&fourteen,brain.data(),6)==6 && shots==old_shots+2);
   list(0x2a8,0);m.attack_attempted=m.move_requested=false;brain[0x4f0]=std::byte{};
   shots=old_shots;victim=old_victim;calls=0;test_bow=-1;
   fourteen=old_unit;g=old_role;entries=old_entries;m.defense_core=0;
   m.attack_priority=old_priorities;m.threats.casts={pair};m.threats.index_casts();
 }
 // 23664 #45. Native ship request points into the pair. The chosen
 // counter has a clear contact tile. No landing without an exact post.
 {
   const auto saved=tiles;const auto count=geo.source.count;
   alignas(8) std::array<std::byte,24> water{};
   water[8]=std::byte{11};geo.source.count=100;
   for(int k:{25,44})put(tiles,k*64+0x10,water.data());
   // #52. A regrouping ship without a role target may strike from
   // reachable water but may not create a new landing permission.
   fourteen.troop=13;
   assert(!ai_contact_step(m,fourteen,2,attack).target);
   {
     const auto old_role=g;const auto saved_shots=shots;auto *saved_victim=victim;
     put(tiles,52*64+0x10,water.data());entries[52*6+4]=std::byte(10);
     shot_range=1;assert(!ai_contact_step(m,fourteen,2,attack).target);
     shot_range=2;assert(ai_contact_step(m,fourteen,2,attack).cell==52);
     g.priority_day=-1;
     assert(run_idle(m,&fourteen,brain.data(),6)==1 && calls==1 && plan::same(forwarded,{5,2}));
     const auto origin=fourteen.position;fourteen.position=forwarded;
     list(0x2a8,1);
     assert(ai_arrived_for_attack(m,fourteen,2));
     assert(run_idle(m,&fourteen,brain.data(),6)==2 && victim==hostile.object && shots==saved_shots+1);
     fourteen.position=origin;g=old_role;
     list(0x2a8,0);m.move_requested=m.attack_attempted=false;brain[0x4f0]=std::byte{};
     calls=0;shots=saved_shots;victim=saved_victim;
     put(tiles,52*64+0x10,static_cast<void*>(nullptr));entries[52*6+4]=std::byte{};
   }
   put(tiles,55*64+0x10,water.data());
   assert(ai_contact_step(m,fourteen,2,attack).cell==55);
   put(tiles,55*64+0x10,static_cast<void*>(nullptr));
   fourteen.troop=13;g.fronting=false;g.target=hostile.object;g.destination={4,4};
   m.defense_core=5;
   assert(!ai_contact_step(m,fourteen,2,attack).target);
   // 29864 #44. Both enemies have native after-move ranks. The primary
   // landing shares a hit. Only the second enemy has a safe landing.
   {
     auto &other=m.units[5];const auto previous=other;
     const auto adj=geo.cells[56].neighbors;
     const auto scores=m.attack_priority;
     alignas(8) std::array<std::byte,128> obj{},model{};
     other.object=obj.data();other.model=model.data();other.position={5,6};
     put(obj,8,other.model);put(model,0x48,other.position);
     geo.cells[56].neighbors={55,-1,-1,-1,-1,-1};
     void *both[]={hostile.object,other.object};
     put(brain,0x2c0,both+0);put(brain,0x2c8,both+2);put(brain,0x2d0,both+2);
     m.attack_priority[other.number-1]=7420;
     m.attack_priority[hostile.number-1]=7288;
     assert(!ai_contact_step(m,fourteen,2,attack).target);
     m.counter_cell_plus_one[other.number-1]=56;
     auto fallback=ai_contact_step(m,fourteen,2,attack);
     assert(fallback.target==&other && fallback.cell==55);
     fire=55;assert(!ai_contact_step(m,fourteen,2,attack).target);fire=-1;
     m.front_owner[55]=12;assert(!ai_contact_step(m,fourteen,2,attack).target);m.front_owner[55]=0;
     put(model,0x48,attack);assert(!ai_contact_step(m,fourteen,2,attack).target);
     put(model,0x48,other.position);
     list(0x2a8,1);assert(!ai_contact_step(m,fourteen,2,attack).target);list(0x2a8,0);
     g.destination={5,5};assert(ai_contact_step(m,fourteen,2,attack).target==&hostile);
     g.destination={4,4};
     assert(ai_battle_move(brain.data()+0xb8,&attack) && calls==1 && plan::same(forwarded,{5,5}));
     assert(g.pursuit_target==other.object && g.pursuit_model==other.model);
     // The game repopulates its direct list on arrival. Commit once,
     // only after rechecking the selected model and actual position.
     const auto origin=fourteen.position;fourteen.position=forwarded;
     put(brain,0x2a8,both+1);put(brain,0x2b0,both+2);put(brain,0x2b8,both+2);
     const auto previous_shots=shots;auto *previous_victim=victim;
     assert(ai_arrived_for_attack(m,fourteen,2));
     assert(run_idle(m,&fourteen,brain.data(),6)==2 && shots==previous_shots+1 && victim==other.object);
     assert(run_idle(m,&fourteen,brain.data(),6)==6 && shots==previous_shots+1);
     list(0x2a8,0);fourteen.position=origin;m.attack_attempted=false;
     shots=previous_shots;victim=previous_victim;
     g.approved_day=g.pursuit_day=-1;g.pursuit_target=g.pursuit_model=nullptr;
     calls=0;m.move_requested=false;brain[0x4f0]=std::byte{};
     other=previous;geo.cells[56].neighbors=adj;m.attack_priority=scores;
     m.counter_cell_plus_one={};list(0x2c0,1);
   }
   g.destination={5,5};
   assert(ai_contact_step(m,fourteen,2,attack).cell==55);
   fire=55;assert(!ai_contact_step(m,fourteen,2,attack).target);fire=-1;
   list(0x2c0,0);assert(!ai_contact_step(m,fourteen,2,attack).target);list(0x2c0,1);
   assert(ai_battle_move(brain.data()+0xb8,&attack)&&calls==1&&plan::same(forwarded,{5,5}));
   g.approved_day=g.pursuit_day=-1;g.pursuit_target=g.pursuit_model=nullptr;
   calls=0;m.move_requested=false;brain[0x4f0]=std::byte{};
   g.fronting=true;g.target=nullptr;fourteen.troop=0;m.defense_core=0;
   tiles=saved;geo.source.count=count;m.automatic=false;
 }
 // The projected hit at the starting cell can become a current hit
 // with equal readiness. Prefer the safer strike when both exist.
 auto same_count=pair;
 same_count.aim={3,5};same_count.cost=28;
 same_count.cells.words[0]|=1ull<<25;
 auto current=pair;current.cost=28;
 auto &pending=ai_battle_roles[12];
 pending.unit=thirteen.object;pending.model=thirteen.model;pending.approved_day=2;
 pending.approved_from=thirteen.position;pending.approved_to={3,6};
 same_count.cells.words[0]|=1ull<<36;
 same_count.cells.words[0]&=~(1ull<<44);
 current.cells.words[0]|=1ull<<27;
 m.threats.casts={same_count,current};m.threats.index_casts();
 assert(ai_contact_step(m,fourteen,2,attack).cell==55);
 m.front_owner[55]=13;
 auto equal_step=ai_contact_step(m,fourteen,2,attack);
 assert(equal_step.cell==44&&equal_step.choice==plan::StrikeChoice::equal);
 assert(ai_battle_move(brain.data()+0xb8,&attack)&&calls==1&&plan::same(forwarded,attack));
 assert(g.pursuit_target==hostile.object);
 calls=0;brain[0x4f0]=std::byte{};m.move_requested=false;g.approved_day=g.pursuit_day=-1;
 m.front_owner[55]=0;pending={};m.threats.casts={pair};m.threats.index_casts();
 assert(ai_contact_step(m,fourteen,2,attack).cell==55);
 m.front_owner[55]=13;assert(!ai_contact_step(m,fourteen,2,attack).target);m.front_owner[55]=0;
 fire=55;assert(!ai_contact_step(m,fourteen,2,attack).target);fire=-1;
 g.hold=true;assert(!ai_contact_step(m,fourteen,2,attack).target);g.hold=false;
 list(0x2c0,0);assert(!ai_contact_step(m,fourteen,2,attack).target);list(0x2c0,1);
 list(0x2a8,1);assert(!ai_contact_step(m,fourteen,2,attack).target);list(0x2a8,0);
 assert(run_idle(m,&fourteen,brain.data(),2)==2 && !calls);
 brain[0x4f0]=std::byte{};
 assert(ai_battle_move(brain.data()+0xb8,&attack)&&calls==1&&plan::same(forwarded,{5,5}));
 assert(!ai_arrived_for_attack(m,fourteen,2)&&!shots);
 fourteen.position=forwarded;
 assert(ai_arrived_for_attack(m,fourteen,2)&&!ai_arrived_for_attack(m,fourteen,3));
 g.pursuit_model=&m;assert(!ai_arrived_for_attack(m,fourteen,2));g.pursuit_model=hostile.model;
 list(0x2a8,1);assert(run_idle(m,&fourteen,brain.data(),6)==2&&shots==1&&victim==hostile.object);
 // 29648 #32/#36. A direct infantry attack survives a front redirect.
 m.move_requested=m.attack_attempted=false;calls=shots=0;brain[0x4f0]=std::byte{};
 g.pursuit_day=-1;g.day_position=fourteen.position;
 assert(!ai_battle_move(brain.data()+0xb8,&outside)&&shots==1&&!calls&&brain[0x4f0]==std::byte(2));
 // 29648 #9/#23/#31/#38. Rebuild both vectors on every decision.
 ++battle_session_id;reset();calls=shots=0;fire=-1;ai_battle_roles={};ai_battle_posts={};
 m.actor=&u;u.position={1,1};twelve.position={3,3};hostile.position={5,1};
 put(targetmodel,0x48,hostile.position);put(brain,8,u.object);
 bow.unit=bow.model=&u;bow.day=2;bow.day_position=u.position;bow.fronting=true;bow.front={9,9};
 m.front_owner.assign(100,0);m.attack_priority={};m.attack_priority[1]=604;
 m.move_requested=m.attack_attempted=m.joining=m.blocked_for_safety=m.no_firing_position=false;
 entries.fill(std::byte{});entries[32*6+4]=std::byte(10);entries[31*6+4]=std::byte(20);
 m.threats={};m.threats.width=m.threats.height=10;
 plan::Threat volley{{},{3,3},2,10,1,1,false,{5,1},0,false};
 for(int i:{11,32,33})volley.cells.words[0]|=1ull<<i;
 m.threats.casts={volley};m.threats.index_casts();
 const AiBattlePoint requested{3,2};
 brain[0x4f0]=std::byte{};
 assert(m.threats.evaluate_at(ai_battle_spacing_board(m,u,2),u.position).shared());
 assert(!ai_battle_move(brain.data()+0xb8,&requested)&&shots==1&&!calls);
 m.attack_attempted=false;brain[0x4f0]=std::byte{};
 assert(run_idle(m,&u,brain.data(),6)==2&&shots==2&&!calls);
 m.attack_attempted=false;brain[0x4f0]=std::byte{};list(0x2a8,0);
 assert(ai_ranged_step(m,u,2,requested).cell==31);
 // A ready shared strike is not a legal way out of a safe cell.
 volley.cells.words[0]&=~(1ull<<11);
 m.threats.casts={volley};m.threats.index_casts();
 fire=31;assert(!ai_ranged_step(m,u,2,requested).target);
 // #71/#72. A planned post without a movement order does not
 // veto the only shot. Approved movement and physical occupancy still count.
 twelve.position={4,6};
 ai_battle_posts[11]={twelve.object,twelve.model,&m,twelve.object,2,3,33,33};
 auto &supporter=ai_battle_roles[11];supporter.unit=twelve.object;supporter.model=twelve.model;
 ai_battle_remember_avoid(m,u,2,requested,{2,10000,2,10,{3,3},{5,1},0,false});
 m.defense_core=5;
 assert(ai_ranged_step(m,u,2,requested).choice==plan::StrikeChoice::projected_only);
 assert(ai_battle_move(brain.data()+0xb8,&requested)&&calls==1&&plan::same(forwarded,requested));
 calls=0;brain[0x4f0]=std::byte{};m.move_requested=false;bow.approved_day=bow.pursuit_day=-1;
 supporter.approved_day=2;supporter.approved_from=twelve.position;supporter.approved_to={3,3};
 assert(!ai_ranged_step(m,u,2,requested).target);
 supporter={};ai_battle_posts[11]={};ai_battle_avoided={};twelve.position={3,3};m.defense_core=0;
 // A mobile two-unit threat is eligible only as a last firing option.
 volley.cost=28;m.threats.casts={volley};m.threats.index_casts();
 auto fallback=ai_ranged_step(m,u,2,requested);
 assert(fallback.cell==32 && fallback.choice==plan::StrikeChoice::ranged_pair);
 assert(ai_battle_move(brain.data()+0xb8,&requested)&&calls==1&&plan::same(forwarded,requested));
 assert(bow.pursuit_target==hostile.object);
 calls=0;brain[0x4f0]=std::byte{};m.move_requested=false;bow.approved_day=bow.pursuit_day=-1;
 twelve.commander=true;assert(!ai_ranged_step(m,u,2,requested).target);twelve.commander=false;
 fire=-1;assert(ai_ranged_step(m,u,2,requested).cell==31);
 volley.cost=0;m.threats.casts={volley};m.threats.index_casts();
 fire=-1;assert(ai_ranged_step(m,u,2,requested).cell==31);
 fire=31;m.front_owner[32]=14;assert(!ai_ranged_step(m,u,2,requested).target);fire=-1;
 put(targetmodel,0x48,requested);assert(!ai_ranged_step(m,u,2,requested).target);
 put(targetmodel,0x48,hostile.position);bow.hold=true;assert(!ai_ranged_step(m,u,2,requested).target);
 bow.hold=false;entries[31*6+2]=std::byte(1);assert(!ai_ranged_step(m,u,2,requested).target);
 entries[31*6+2]=std::byte{};m.front_owner[32]=0;m.no_firing_position=false;
 assert(ai_battle_move(brain.data()+0xb8,&requested)&&calls==1&&plan::same(forwarded,{3,1}));
 assert(!ai_arrived_for_attack(m,u,2));u.position=forwarded;
 assert(!ai_arrived_for_attack(m,u,2));list(0x2a8,1);
 assert(ai_arrived_for_attack(m,u,2));
 m.move_requested=false;assert(run_idle(m,&u,brain.data(),6)==2&&shots==3&&calls==1);
 // No direct list, no reusing action 2. An idle decision can open a
 // new firing position even without joining or a known tactic.
 u.position={1,1};bow.day_position=u.position;bow.approved_day=bow.pursuit_day=-1;
 list(0x2a8,0);m.attack_attempted=false;m.threats={};entries[32*6+4]=std::byte{};
 assert(run_idle(m,&u,brain.data(),2)==2&&calls==1);
 assert(run_idle(m,&u,brain.data(),6)==1&&calls==2&&plan::same(forwarded,{3,1}));
 // A blocked shot unlocks only a strictly closer non-shared approach on
 // the next day. A day gap, relocation or invalid range prevents reuse.
 bow.priority_day=bow.approved_day=bow.pursuit_day=-1;m.move_requested=m.no_firing_position=false;
 entries.fill(std::byte{});entries[21*6+4]=std::byte(10);entries[1*6+4]=std::byte(10);
 assert(run_idle(m,&u,brain.data(),6)==6&&bow.stalled_day==2&&calls==2);
 assert(!ai_ranged_step(m,u,2,requested).target);
 bow.day=4;assert(!ai_ranged_step(m,u,4,requested).target);
 bow.day=3;bow.stalled_at={1,2};assert(!ai_ranged_step(m,u,3,requested).target);
 bow.stalled_at=u.position;m.ranged_reach=0;assert(!ai_ranged_step(m,u,3,requested).target);
 m.ranged_reach=3;assert(!ai_ranged_step(m,u,3,requested).approach&&ai_ranged_step(m,u,3,requested).cell==21);
 m.ranged_reach=2;assert(ai_ranged_step(m,u,3,requested).approach);
 m.threats.width=m.threats.height=10;volley.cells.words[0]|=1ull<<21;m.threats.casts={volley};m.threats.index_casts();
 assert(!ai_ranged_step(m,u,3,requested).target);
 m.threats={};brain[0x28]=std::byte(3);m.no_firing_position=false;
 assert(run_idle(m,&u,brain.data(),6)==1&&calls==3&&plan::same(forwarded,{2,1})&&bow.stalled_day==-1);
 brain[0x28]=std::byte(2);
 bow.approved_day=bow.pursuit_day=bow.priority_day=-1;bow.day=2;
 m.move_requested=false;entries[31*6+4]=std::byte(20);accept_move=false;
 assert(run_idle(m,&u,brain.data(),6)==6&&calls==4&&bow.approved_day==-1);
 assert(run_idle(m,&u,brain.data(),6)==6&&calls==4);
 accept_move=true;
 // 24248 #15: cavalry already has action 2. Neither regroup nor
 // recovery may overwrite it with a move.
 ++battle_session_id;reset();calls=shots=0;fire=-1;ai_battle_roles={};ai_battle_posts={};
 m.attack_attempted=m.blocked_for_safety=m.move_requested=false;
 m.joining=true;m.actor=&twelve;twelve.troop=6;twelve.position={5,4};
 r.unit=r.model=&twelve;r.fronting=true;r.day=2;r.front={4,4};r.day_position=twelve.position;
 entries.fill(std::byte{});entries[44*6+4]=std::byte(10);
 assert(run_idle(m,&twelve,brain.data(),2)==2&&!calls&&r.priority_day==-1);
 // 24248 #33. A new caster can hit the same two survivors. Split while
 // preserving the adjacent attack, even with a distant formation post.
 auto &fifteen=m.units[4];m.actor=&fifteen;auto &rr=ai_battle_roles[14];
 m.front_owner.assign(100,0);m.attack_priority={};m.attack_priority[1]=559;
 fifteen.position={3,3};twelve.position={3,4};hostile.position={2,2};
 rr.unit=rr.model=&fifteen;rr.fronting=true;rr.day=2;rr.day_position=fifteen.position;rr.front={9,9};
 ai_multi_hits.remember(battle_session_id,m.root,2,{ai_identity(twelve),ai_identity(fifteen)});
 m.threats={};m.threats.width=m.threats.height=10;
 plan::Threat paired{{},{3,4},1,10,3,8,false,{4,3},0,false};
 for(int i:{23,33,34})paired.cells.words[0]|=1ull<<i;
 m.threats.casts={paired};m.threats.index_casts();
 entries.fill(std::byte{});entries[23*6+4]=std::byte(10);entries[32*6+4]=std::byte(10);
 brain[0x4f0]=std::byte{};const AiBattlePoint unsafe{2,3};
 assert(ai_battle_move(brain.data()+0xb8,&unsafe)&&calls==1&&plan::same(forwarded,{3,2}));
 assert(ai_split_survivors(m,fifteen,2)<0 && rr.approved_day==2);
 // Relief requires two helpers, separate cells, and an actual native
 // approval. Slot reuse cancels only the affected assignment.
 ++battle_session_id;reset();ai_battle_roles={};ai_battle_posts={};ai_battle_relief_book={};
 m.threats={};m.attack_priority={};m.move_requested=m.joining=false;m.front_owner.assign(100,0);
 for(int i=0;i<100;i++){
   geo.cells[i].neighbors.fill(-1);int n=0;
   for(int k=0;k<100;k++)if(plan::distance(geo.cells[i].point,geo.cells[k].point)==1)
     geo.cells[i].neighbors[n++]=k;
   m.guard_routes.nodes[i]={10,1,10};
 }
 // 27468 #16/#25. An unsafe attack first results in a safe approach.
 // The next day a lateral flank is allowed for that same enemy only.
 m.actor=&fifteen;put(brain,8,fifteen.object);m.attack_priority[1]=855;
 m.attack_attempted=m.blocked_for_safety=m.dispersing=false;m.blocked_strike=nullptr;
 calls=shots=0;fire=-1;accept_move=true;
 fifteen.position={1,1};twelve.position={4,2};hostile.position={5,1};
 u.position={9,8};thirteen.position={9,9};fourteen.position={8,9};m.units[5].position={8,8};
 rr.unit=rr.model=&fifteen;rr.fronting=true;rr.day=2;rr.day_position=fifteen.position;rr.front={4,1};
 put(targetmodel,0x48,hostile.position);list(0x2a8,0);list(0x2c0,1);
 entries.fill(std::byte{});entries[41*6+4]=std::byte(20);entries[31*6+4]=std::byte(10);
 m.threats.width=m.threats.height=10;
 plan::Threat danger{{},{4,2},2,10,1,1,false,{5,1},0,false};
 for(int i:{41,42})danger.cells.words[0]|=1ull<<i;
 m.threats.casts={danger};m.threats.index_casts();
 assert(run_idle(m,&fifteen,brain.data(),6)==1&&calls==1&&plan::same(forwarded,{3,1}));
 assert(rr.pursuit_blocked_day==2&&rr.blocked_enemy==hostile.object&&!m.infantry_flank);
 fifteen.position=forwarded;m.move_requested=false;m.blocked_strike=nullptr;
 entries[30*6+4]=std::byte(15);
 assert(run_idle(m,&fifteen,brain.data(),6)==6&&calls==1);
 brain[0x28]=std::byte(3);rr.day=3;rr.day_position=fifteen.position;
 rr.blocked_model=&m;assert(!ai_contact_step(m,fifteen,3,{4,1}).target);
 rr.blocked_model=hostile.model;
 fire=30;assert(!ai_contact_step(m,fifteen,3,{4,1}).target);fire=-1;
 m.front_owner[30]=14;assert(!ai_contact_step(m,fifteen,3,{4,1}).target);m.front_owner[30]=0;
 assert(run_idle(m,&fifteen,brain.data(),6)==1&&calls==2&&plan::same(forwarded,{3,0}));
 assert(rr.flank_day==3&&rr.pursuit_blocked_day==3);
 fifteen.position=forwarded;rr.day=4;rr.day_position=fifteen.position;
 brain[0x4f0]=std::byte{};m.move_requested=false;m.blocked_strike=nullptr;
 assert(!ai_contact_step(m,fifteen,4,{4,1}).target);
 m.threats={};assert(ai_contact_step(m,fifteen,4,{4,1}).cell==41);
 brain[0x28]=std::byte(2);m.attack_priority={};m.blocked_strike=nullptr;
 ai_battle_roles={};ai_battle_relief_book={};calls=0;
 int spots[]={98,45,99,15,75,44,90};
 for(int i=0;i<7;i++){
   auto &v=m.units[i];v.position=geo.cells[spots[i]].point;v.strength=i==5?200:100;
   v.guard_position=m.regions[0].center;v.guarding=true;
 }
 fourteen.strength=65;m.actor=&fourteen;g.unit=g.model=&fourteen;g.guard=&m;g.day=2;g.day_position=fourteen.position;
 ai_sync_relief(m,2);
 assert(ai_choose_relief(m,fourteen,m.regions[0],&fourteen,&thirteen,2)<0);
 // The two shared neighbors of ally 45 and enemy 44 are the only
 // legal inner support cells. Exclude distant or reserved endpoints.
 m.relief_depth=2;m.regions[0].core_radius=1;
 for(auto &node:m.guard_routes.nodes)node.second.steps=3;
 assert(ai_choose_relief(m,fourteen,m.regions[0],&u,&thirteen,2)<0);
 for(auto &node:m.guard_routes.nodes)node.second.steps=1;
 fourteen.movement=fifteen.movement=10;
 assert(ai_choose_relief(m,fourteen,m.regions[0],&u,&thirteen,2)<0);
 fourteen.movement=fifteen.movement=60;
 const int local=ai_choose_relief(m,fourteen,m.regions[0],&u,&thirteen,2);
 assert(local>=0&&std::wcscmp(m.relief_reason,L"inner_assigned")==0);
 assert(plan::distance(geo.cells[local].point,twelve.position)==1);
 assert(plan::distance(geo.cells[local].point,m.units[5].position)==1);
 assert(ai_battle_relief_book.jobs[14].goal==local);
 m.relief_cell=local;entries.fill(std::byte{});entries[local*6+4]=std::byte(20);
 assert(run_idle(m,&fourteen,brain.data(),6)==1 && plan::same(forwarded,geo.cells[local].point));
 assert(ai_battle_relief_book.jobs[14].accepted);
 m.move_requested=false;g.approved_day=g.priority_day=-1;m.relief_cell=-1;
 // A new direct attack takes priority over an uncommitted rotation.
 ai_battle_relief_book={};ai_sync_relief(m,2);
 m.relief_cell=ai_choose_relief(m,fourteen,m.regions[0],&u,&thirteen,2);
 assert(m.relief_cell>=0);put(brain,8,fourteen.object);put(targetmodel,0x48,hostile.position);
 list(0x2a8,1);m.attack_priority[1]=400;brain[0x4f0]=std::byte{};calls=shots=0;
 assert(!ai_battle_move(brain.data()+0xb8,&outside)&&shots==1&&!calls&&m.relief_cell<0);
 assert(!ai_battle_relief_book.jobs[14].target.id);
 list(0x2a8,0);m.attack_priority={};m.attack_attempted=false;brain[0x4f0]=std::byte{};
 ai_battle_relief_book={};ai_sync_relief(m,2);m.relief_depth=0;
 m.relief_cell=ai_choose_relief(m,fourteen,m.regions[0],&u,&thirteen,2);
 assert(std::wcscmp(m.relief_reason,L"assigned")==0);
 assert(m.relief_cell>=0 && ai_battle_relief_book.jobs[14].target.id==12 && ai_battle_relief_book.jobs[15].target.id==12);
 assert(ai_battle_relief_book.jobs[15].step!=m.relief_cell);
 entries.fill(std::byte{});entries[m.relief_cell*6+4]=std::byte(20);
 assert(run_idle(m,&fourteen,brain.data(),6)==1 && ai_battle_relief_book.jobs[14].accepted);
 assert(!ai_battle_relief_book.jobs[14].arrived);
 fourteen.position=forwarded;ai_sync_relief(m,2);assert(ai_battle_relief_book.jobs[14].arrived);
 ai_battle_relief_book.acted[14]=ai_identity(fourteen);
 rr={};rr.unit=rr.model=&fifteen;rr.guard=&m;rr.day=2;rr.day_position=fifteen.position;
 m.actor=&fifteen;m.move_requested=false;
 const int second_step=ai_choose_relief(m,fifteen,m.regions[0],&u,&thirteen,2);
 assert(second_step>=0 && second_step!=m.relief_cell && ai_battle_relief_book.jobs[15].target.id==12);
 m.relief_cell=second_step;entries[second_step*6+4]=std::byte{20};
 assert(run_idle(m,&fifteen,brain.data(),6)==1 && ai_battle_relief_book.jobs[15].accepted);
 fifteen.model=&m;ai_sync_relief(m,2);assert(!ai_battle_relief_book.jobs[15].target.id&&ai_battle_relief_book.jobs[14].accepted);
 twelve.model=&m;ai_sync_relief(m,2);assert(!ai_battle_relief_book.jobs[14].target.id);
 // Turn-boundary fire. Real PK tile, terrain and unit model offsets.
 ++battle_session_id;reset();ai_battle_roles={};ai_battle_posts={};ai_battle_relief_book={};
 m.move_requested=m.attack_attempted=m.blocked_for_safety=m.fire_attempted=false;
 m.joining=m.retry_move=m.dispersing=false;m.attack_priority={};m.relief_cell=-1;
 m.threats={};m.front_owner.assign(100,0);m.automatic=true;m.defender=true;
 m.actor=&twelve;twelve.model=targetmodel.data();twelve.position={1,1};twelve.status=0;
 m.units[0].position={9,9};m.units[2].position={8,9};fourteen.position={9,8};fifteen.position={8,8};
 m.units[5].position={7,8};hostile.position={7,9};put(brain,8,twelve.object);
 geo.source.count=100;fire=-2;tiles.fill(std::byte{});
 alignas(8) std::array<std::byte,24> ground{};ground[8]=std::byte{2};
 for(int i=0;i<100;++i)put(tiles,i*64+0x10,ground.data());
 put(targetmodel,0x40,geo.source.tile(11));m.fire_grid=0;
 auto burn=[&](int i,bool value){tiles[64*i+0x38]=std::byte(value);};
 auto fresh=[&](){
   brain[0x4f0]=std::byte{};calls=shots=0;
   m.move_requested=m.attack_attempted=m.blocked_for_safety=m.fire_attempted=false;
   entries.fill(std::byte{});accept_move=true;
 };
 fresh();burn(21,true);assert(ai_battle_cell_burning(m,21)&&!ai_battle_cell_burning(m,11));
 for(int water:{11,12}){
   ground[8]=std::byte(water);assert(!ai_battle_cell_burning(m,21));
   burn(11,true);assert(run_idle(m,&twelve,brain.data(),6)==6&&!calls&&!m.fire_attempted);
   burn(11,false);fresh();
 }
 ground[8]=std::byte(2);assert(ai_battle_cell_burning(m,21));
 // A path across 2,1 may end beyond it. Never deny the clear endpoint.
 const AiBattlePoint clear{3,1},hot{2,1};
 entries[21*6+4]=std::byte(10);entries[31*6+4]=std::byte(20);
 assert(ai_battle_move(brain.data()+0xb8,&clear)&&calls==1&&plan::same(forwarded,clear));
 // A late fire on a cavalry objective must change the actual dispatch.
 r.unit=twelve.object;r.model=twelve.model;r.chase=&hostile;r.chase_turn=2;r.destination=hot;
 fresh();entries[21*6+4]=std::byte(10);entries[31*6+4]=std::byte(20);
 assert(ai_battle_move(brain.data()+0xb8,&clear)&&calls==1&&plan::same(forwarded,clear)&&m.fire_attempted);
 assert(!ai_battle_move(brain.data()+0xb8,&hot)&&calls==1);
 fresh();r={};entries[21*6+4]=std::byte(10);
 assert(!ai_battle_move(brain.data()+0xb8,&hot)&&!calls&&m.blocked_for_safety);
 // #50. One fire exit puts the unit beside a real ally expected to
 // leave. Three unapproved posts overlap the other, physically clear exit.
 {
   fresh();burn(11,true);m.threats.width=m.threats.height=10;
   m.defense_core=2;
   const auto before=u.position;u.position={3,2};
   ai_battle_posts[10]={u.object,u.model,&m,u.object,2,2,75,75};
   ai_battle_posts[12]={thirteen.object,thirteen.model,&m,thirteen.object,2,2,52,52};
   ai_battle_posts[13]={fourteen.object,fourteen.model,&m,fourteen.object,2,2,53,53};
   plan::Threat actual{{},{3,2},1,15,1,1,false,{7,9},0,false};
   for(int k:{31,32})actual.cells.words[0]|=1ull<<k;
   plan::Threat tentative{{},{5,2},1,15,1,1,false,{7,9},0,false};
   for(int k:{51,52,53})tentative.cells.words[0]|=1ull<<k;
   m.threats.casts={actual,tentative};m.threats.index_casts();
   entries[31*6+4]=std::byte(20);entries[51*6+4]=std::byte(40);
   assert(ai_fire_endpoint(m,twelve,clear,true)==51);
   assert(ai_battle_move(brain.data()+0xb8,&clear)&&calls==1&&plan::same(forwarded,{5,1}));
   // If every exit is dangerous, still leave a burning tile.
   fresh();entries[31*6+4]=std::byte(20);
   assert(ai_fire_endpoint(m,twelve,clear,true)==31);
   m.threats={};ai_battle_posts={};u.position=before;
   entries[66*6+4]=std::byte(10);
   assert(ai_fire_endpoint(m,twelve,{6,6},true)==31);
   burn(11,false);m.defense_core=0;
 }
 // A clear route appeared. Native rejection must not cause a second submission.
 fresh();burn(11,true);entries[21*6+4]=std::byte(10);entries[31*6+4]=std::byte(20);
 assert(run_idle(m,&twelve,brain.data(),2)==2&&!calls);
 assert(run_idle(m,&twelve,brain.data(),6)==1&&calls==1&&plan::same(forwarded,clear));
 fresh();accept_move=false;entries[31*6+4]=std::byte(20);
 assert(run_idle(m,&twelve,brain.data(),6)==6&&calls==1);
 assert(run_idle(m,&twelve,brain.data(),6)==6&&calls==1);
 fresh();m.automatic=false;m.defender=false;
 assert(ai_battle_move(brain.data()+0xb8,&hot)&&calls==1&&plan::same(forwarded,hot));
 fresh();m.automatic=true;entries[31*6+4]=std::byte(20);
 assert(ai_battle_move(brain.data()+0xb8,&hot)&&calls==1&&plan::same(forwarded,clear));
 fresh();burn(11,false);burn(21,false);assert(!ai_battle_cell_burning(m,21));
 // 32384 #25. The shortest regroup step leaves the commander
 // beside a stronger enemy. Accept a slightly longer advancing route.
 fresh();m.defender=m.automatic=true;m.joining=true;m.actor=&u;u.commander=true;
 u.position={2,5};put(brain,8,u.object);m.units[5].position={2,6};m.units[5].strength=120000;
 ai_battle_roles={};ai_battle_posts={};ai_battle_relief_book={};m.threats={};fire=-1;
 m.front_owner.assign(100,0);
 bow.unit=u.object;bow.model=u.model;bow.fronting=true;bow.front={6,8};
 bow.day=2;bow.day_position=u.position;brain[0x28]=std::byte(2);
 m.guard_routes.nodes.clear();
 m.guard_routes.nodes[25].cost=100;m.guard_routes.nodes[35].cost=60;m.guard_routes.nodes[44].cost=80;
 entries[35*6+4]=std::byte(14);entries[44*6+4]=std::byte(28);
 AiBattlePoint march{2,4};
 assert(ai_battle_move(brain.data()+0xb8,&march)&&calls==1&&plan::same(forwarded,{4,4}));
 fresh();fire=44;entries[35*6+4]=std::byte(14);entries[44*6+4]=std::byte(28);
 assert(ai_battle_move(brain.data()+0xb8,&march)&&calls==1&&plan::same(forwarded,{3,5}));
 // A native mobile order keeps the unit on its own guard roster.
 AiBattleRegion castle{&m,{2,5},1,1,5,12};
 u.guarding=false;u.mobile=true;bow.guard=castle.building;
 assert(ai_guard_duty(u,castle,2));
 bow.guard=&u;assert(!ai_guard_duty(u,castle,2));bow.guard=castle.building;
 bow.target=hostile.object;assert(!ai_guard_duty(u,castle,2));bow.target=nullptr;
 bow.model=&m;assert(!ai_guard_duty(u,castle,2));bow.model=u.model;
 u.guarding=true;u.mobile=false;u.guard_position=castle.center;assert(ai_guard_duty(u,castle,2));
 u.guard_position={1,1};assert(!ai_guard_duty(u,castle,2));
 // A landing stops this guard's crossing plan. Recompute it for the next guard.
 alignas(8) std::array<std::byte,24> river{},crossing{};
 river[8]=std::byte(11);crossing[8]=std::byte(16);
 put(tiles,35*64+0x10,crossing.data());put(tiles,45*64+0x10,river.data());
 geo.cells[25].neighbors={26,35,-1,-1,-1,-1};geo.cells[26].neighbors={25,-1,-1,-1,-1,-1};
 geo.cells[35].neighbors={25,45,-1,-1,-1,-1};geo.cells[45].neighbors={35,-1,-1,-1,-1,-1};
 m.guard_routes.nodes[35].steps=1;hostile.position={4,5};m.units[5].position={2,6};
 bool landed=false;
 assert(ai_battle_crossings(m,1,castle,landed).empty()&&landed);
 m.units[5].position={9,9};
 assert(ai_battle_crossings(m,1,castle,landed).size()==1&&!landed);
 assert(!dropped);std::puts("movement dispatch OK");
}
'''

with tempfile.TemporaryDirectory() as work:
    folder = Path(work)
    (folder / "scripts").mkdir()
    (folder / "scripts/developer_mode").touch()
    (folder / "movement.cpp").write_text(head, encoding="utf-8")
    subprocess.run(["cl", "/nologo", "/EHsc", "/W4", "/utf-8", "/std:c++latest", "/O2",
                    "/I" + str(root), "movement.cpp"], cwd=folder, check=True)
    subprocess.run([str(folder / "movement.exe")], cwd=folder, check=True)
