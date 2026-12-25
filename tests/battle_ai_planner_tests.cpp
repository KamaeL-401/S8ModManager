#include "../src/scripting/battle_ai_planner.h"
#undef NDEBUG
#include <cassert>
#include <cstdio>
#include <cstring>
#include <string_view>

using namespace s8::battle_compare;

int main() {
  {
    assert(escape_contact(5,6,6,-1,4,true));
    assert(!escape_contact(5,6,6,-1,4,false));
    assert(!escape_contact(5,6,7,-1,4,true));
    assert(!escape_contact(5,5,6,-1,4,true));
    assert(!escape_contact(5,INT32_MAX,INT32_MAX,-1,4,true));
    assert(!escape_contact(5,6,6,3,4,true));
    assert(escape_contact(5,6,6,3,5,true));
    assert(return_score(12,1,4,4,30,24)<return_score(0,0,1,1,5,8));
    assert(return_score(12,0,4,4,30,24)<return_score(9,1,1,1,5,8));
  }

  {
    // Stationary / reachable after moving / morale-dependent. A single
    // target forecast must never block a pair or double count a caster.
    ThreatMap m;
    m.width=m.height=10;
    SingleRange s{{},{2,3},1,14,3,10,true,false};
    s.aims.words[0]=1ull<<45;
    m.singles={s,s};

    auto mobile=s;
    mobile.stationary=false;
    mobile.origin={3,3};
    m.singles.push_back(mobile);

    auto extra=mobile;
    extra.caster=2;
    m.singles.push_back(extra);
    extra.caster=3;
    extra.conditional=true;
    m.singles.push_back(extra);
    assert((m.single_pressure({4,5})==std::tuple{1,1,1}));
    assert((m.single_pressure({5,4})==std::tuple{0,0,0}));
    assert(!m.evaluate_at({},{4,5}).shared() && m.casts.empty());
    assert(match_cast({},1,14,3,{3,3},{4,5},m.singles)==ForecastMatch::exact);
    assert(match_cast({},1,14,3,{2,3},{4,6},m.singles)==ForecastMatch::aim_missing);
    assert(match_cast({},1,14,3,{9,9},{4,5},m.singles)==ForecastMatch::origin_missing);
    assert(match_cast({},1,14,2,{3,3},{4,5},m.singles)==ForecastMatch::tactic_missing);

    PostProgress p;
    Identity id{11,&m,&s};
    Reassignment reassigned{id,&m,4,32};
    assert(reassigned.pending(id,&m,4) && reassigned.pending(id,&m,5));
    assert(!reassigned.pending(id,&m,6) && !reassigned.pending(id,&m,3));
    assert(!reassigned.pending(id,&s,4) && !reassigned.pending({11,&s,&s},&m,4));
    assert(!p.update(id,&m,32,4,4,false));
    assert(!p.update(id,&m,32,5,4,false));
    assert(!p.update(id,&m,32,5,4,false));
    assert(p.update(id,&m,32,6,4,false));
    assert(!p.update(id,&m,33,6,4,false));
    assert(!p.update(id,&m,33,7,4,false));
    assert(!p.update(id,&m,33,8,3,false));
    assert(!p.update(id,&m,33,9,3,false));
    assert(!p.update(id,&m,33,10,3,true));
    assert(!p.update(id,&m,33,11,0,false));
    assert(!p.update(id,&m,33,1,3,false));
  }

  {
    ArrivalRoster roster;
    Identity initial{8,&roster,&roster},newcomer{13,&roster,&initial};
    roster.begin(3,true);
    roster.observe(initial);
    roster.day=3;
    assert(!roster.fresh(initial,3));
    roster.begin(4,true);
    roster.observe(initial);
    roster.observe(newcomer);
    roster.day=4;
    assert(!roster.fresh(initial,4) && roster.fresh(newcomer,4));
    roster.begin(4,true);
    roster.observe(newcomer);
    assert(roster.fresh(newcomer,4));
    roster.begin(5,true);
    roster.day=5;
    assert(!roster.fresh(newcomer,5));
    assert(roster.delayed(newcomer,5) && !roster.delayed(initial,5));
    roster.begin(5,true);
    assert(roster.delayed(newcomer,5));
    roster.begin(6,true);
    roster.day=6;
    assert(!roster.delayed(newcomer,6));
    roster.begin(1,true);
    roster.observe(newcomer);
    roster.day=1;
    assert(!roster.fresh(newcomer,1));
    roster.observe(newcomer,12500);
    roster.observe(newcomer,1053);
    assert(roster.vulnerable(newcomer,1053));
    assert(roster.vulnerable(newcomer,3125) && !roster.vulnerable(newcomer,3126));

    Identity replacement{newcomer.id,&roster,&newcomer};
    roster.observe(replacement,3000);
    assert(!roster.vulnerable(replacement,2000));
    assert(roster.vulnerable(replacement,1500) && !roster.vulnerable(replacement,0));

    DefenseOperation op;
    op.update(3,true,8,10,5,{},false,false,false);
    assert(op.inner() && op.recovery_percent==-1);
    op.update(4,true,5,10,5,{84447,62906,0,21541,true},false,false,true);
    assert(op.emergency() && !op.live.line.peak && op.recovery_peak==62906 && op.recovery_percent==100);
    op.update(5,true,2,10,5,{85306,1640,0,83666,true},false,false,true);
    assert(op.recovery_percent==2 && op.recovery_day==3);
    op.update(6,true,1,10,5,{55486,0,0,55486,false},false,false,true);
    assert(op.recovery_percent==0 && op.recovery_peak==62906);
    op.update(7,true,15,10,5,{},false,false,false);
    assert(op.inner() && op.calm_since==7);
    op.update(7,true,15,10,5,{},false,false,false);
    assert(op.inner());
    op.update(8,true,15,10,5,{},false,false,false);
    assert(!op.inner() && op.recovery_percent==-1 && op.recovery_peak==0);
    op.update(9,true,3,10,5,{100,100,0,0,true},false,false,true);
    op.update(10,true,12,10,5,{100,60,0,40,true},false,false,false);
    assert(!op.inner());
  }

  {
    // 34640 #72. No leader has reached a designated lane. An assignment
    // is not an arrival, and a landing is not itself a core emergency.
    DefenseOperation local;
    LinePower field{50000,0,0,50000,false};
    field.observe_local(6000,true);
    field.observe_local(4000,false);
    local.update(5,true,1,10,5,field,false,false,true);
    assert(local.local_percent==60 && !local.needs_rally() && local.recovery_percent==-1);
    field.observe_local(5000,false);
    local.update(6,true,1,10,5,field,false,false,true);
    assert(local.local_percent==40 && local.needs_rally());

    DefenseOperation castle, fort;
    LinePower arriving{64954,14416,0,50538,false};
    castle.update(9,true,14,10,5,arriving,false,false,false);
    assert(castle.phase==DefensePhase::deploy && !castle.allow_pack() && !castle.live.line.peak);
    castle.update(9,true,14,10,5,{64954,30000,0,34954,true},false,false,false);
    assert(castle.phase==DefensePhase::hold && castle.allow_pack() && castle.live.line.peak==30000);
    castle.update(9,true,14,10,5,{64954,18000,0,46954,true},false,false,false);
    assert(!castle.inner()); // exactly 60%
    castle.update(9,true,14,10,5,arriving,false,false,false);
    assert(castle.phase==DefensePhase::regroup && !castle.allow_pack());
    assert(!castle.assigned_baseline.inner_depth && castle.live.line.inner_depth==6);
    assert(castle.relief_radius(false,5)==6 && castle.relief_radius(true,5)==5);
    castle.update(9,true,14,10,5,arriving,false,false,false);
    assert(castle.inner()); // cannot bounce back on the same day
    castle.update(10,true,14,10,5,arriving,true,false,false);
    assert(castle.inner());
    castle.update(10,true,14,10,5,arriving,false,false,false);
    assert(!castle.inner() && !castle.live.formed && !castle.live.line.peak);
    fort.update(10,true,8,7,3,{},false,true,false);
    assert(fort.inner() && !fort.emergency() && !castle.inner());
    castle.update(11,true,12,10,5,{},false,false,true);
    assert(castle.emergency() && castle.inner() && castle.relief_radius(false,5)==5);
    assert(defense_step(5,3,5) && !defense_step(5,3,6));
    assert(defense_step(5,8,7) && !defense_step(5,8,8) && !defense_step(5,8,INT32_MAX));
    assert(defense_step(0,3,7));
    castle.update(11,true,14,10,5,{},false,false,false);
    assert(castle.phase==DefensePhase::regroup);
    castle.update(11,false,14,10,5,{},false,false,false);
    assert(castle.phase==DefensePhase::deploy);
    castle.update(12,false,3,10,5,{},false,false,true);
    castle.update(1,false,14,10,5,{},false,false,false);
    assert(!castle.inner());
  }

  {
    // 34640 #71/#72: projected-only pair at (19,15). Repeat history must
    // survive for a real pair but cannot turn an unsent post into a hit.
    ThreatMap m;
    m.width=30;
    m.height=20;
    Threat flame{{},{19,15},1,21,3,2,false,{18,15},10,false};
    for (int i:{395,414}) flame.cells.words[i/64]|=1ull<<(i%64);
    m.casts={flame};
    m.index_casts();

    for (int id:{13,9}) {
      Board b{};
      b.actor=id;
      b.count=2;
      b.units[0]={id,{22,12},{21,14},0,8367,true};
      b.units[1]={12,{18,16},{20,14},0,7298,true};
      b.avoided.push_back({{19,15},{19,15},1,21});
      b.tentative=1ull<<11;

      auto step=m.evaluate_at(b,{19,15});
      assert(step.hits()==2 && !step.now.count && step.repeat.count==2);
      assert(!m.evaluate_at(b,{19,15},true).shared());
      assert(ranked_strike(m,b,{19,15},{},step,true,0)==StrikeChoice::projected_only);
      b.tentative=0; // native accepted, not a speculative post
      assert(ranked_strike(m,b,{19,15},{},step,true,0)==StrikeChoice::reject);
      b.tentative=1ull<<11;
      b.units[1].at={20,14};
      step=m.evaluate_at(b,{19,15});
      assert(step.now.count==2 && ranked_strike(m,b,{19,15},{},step,true,0)==StrikeChoice::reject);
    }
  }

  {
    // 32384 #15. Preserve a ranked attack when only the observed
    // distribution changed. Ordinary movement still uses pursuit_safe.
    Danger stay{}, move{};
    stay.next.count=move.now.count=3;
    stay.ready_hits=move.ready_hits=move.observed_ready=3;
    assert(!pursuit_safe(stay,move));
    assert(strike_choice(stay,move,false,1)==StrikeChoice::equal);
    move.observed_stationary=3;
    assert(strike_choice(stay,move,false,1)==StrikeChoice::reject);
    move.observed_stationary=0;
    move.paired=true;
    assert(strike_choice(stay,move,true,1)==StrikeChoice::reject);
    move.paired=false;
    move.repeat.count=2;
    assert(strike_choice(stay,move,false,0)==StrikeChoice::reject);
    move.repeat={};
    move.now.count=4;
    assert(strike_choice(stay,move,false,0)==StrikeChoice::reject);

    // 32384 #27. Only a genuine firing step may open a new ready pair.
    move.now.count=move.ready_hits=move.observed_ready=2;
    assert(strike_choice({},move,false,0)==StrikeChoice::reject);
    assert(strike_choice({},move,true,1)==StrikeChoice::ranged_pair);
    move.stationary_hits=2;
    assert(strike_choice({},move,true,1)==StrikeChoice::reject);
    assert(strike_choice({},move,true,0)==StrikeChoice::ranged_pair);
    move.includes_commander=true;
    assert(strike_choice({},move,true,0)==StrikeChoice::reject);

    Board b{};
    b.count=1;
    b.units[0]={1,{2,6},{},120000,20279,false,false,true};
    assert(commander_risk(b,{4,4},40000)<commander_risk(b,{3,5},40000));
    b.units[0].available=false;
    assert(commander_risk(b,{4,4},40000)==commander_risk(b,{3,5},40000));
  }

  {
    // 26864. Three garrison units, then seven reinforcements. Never
    // include commander 11 or assign a second wave within the same day.
    RaidPlan r;
    int camp{}, replacement{};
    std::vector<RaidBid> b{{{11},1,15000,false,false},{{12},3,16000,false,true},
                           {{13},3,7000,false,true},{{1},6,20000,true,false}};
    r.update(3,&camp,false,b);
    assert(r.count==1 && r.slot({12})==0 && r.kept==2 && r.reserve==22000 && r.sent==16000);
    for (int i=14;i<=20;++i) b.push_back({{i},2,9000,false,true});
    r.update(3,&camp,false,b);
    assert(r.count==1 && r.slot({12})==0 && r.slot({14})<0);
    b[3].steps=2;
    b[3].power=17000;
    r.update(4,&camp,false,b);
    assert(r.count==2 && r.kept==8 && r.slot({14})==0 && r.slot({15})==1 && r.opposition==17000);

    std::ranges::reverse(b);
    r.update(4,&camp,false,b);
    assert(r.slot({14})==0 && r.slot({15})==1);
    r.update(4,&camp,true,b);
    r.update(4,&camp,false,b);
    assert(r.count==0 && r.sent==0);
    r.update(5,&camp,false,b);
    assert(r.count==2);
    for (auto &bid:b) if (bid.key.id==14) bid.key.model=&replacement;
    r.update(5,&camp,false,b);
    assert(!r.count);
    b={{{11},1,10,false,false},{{12},3,60,false,true},{{13},2,10,false,false}};
    r.update(6,&camp,false,b);
    assert(!r.count); // sole eligible unit would take more than half
    b[1].power=20;
    b.push_back({{1},3,20,true,false});
    r.update(7,&camp,false,b);
    assert(!r.count); // a simultaneous tie is insufficient
    b.pop_back();
    b.pop_back();
    r.update(8,&camp,false,b);
    assert(!r.count);

    ThreatMap m;
    assert(m.water_crowd(true,3)==0);
    m.special_ready=true;
    assert(m.water_crowd(true,3)==3 && !m.water_crowd(false,3) && m.casts.empty());
  }

  {
    // 27468 #21. The planned post could be hit with an ally, but the
    // proposed firing cell exposes that ally in the actual formation.
    Board b{};
    b.actor=13;
    b.count=2;
    b.units[0]={12,{4,4},{6,4},9000,9500,true};
    b.units[1]={13,{6,5},{-1,-1},9000,9500,true};

    ThreatMap m{};
    m.width=m.height=10;
    Threat current{{},{4,4},1,10,3,8,false,{5,4},10,false};
    Threat projected{{},{6,4},1,10,3,8,false,{5,4},10,false};
    for(int i:{34,44}) current.cells.words[i/64]|=1ull<<(i%64);
    for(int i:{64,65}) projected.cells.words[i/64]|=1ull<<(i%64);
    m.casts={current,projected};
    m.index_casts();

    auto hold=m.evaluate_at(b,{6,5}), step=m.evaluate_at(b,{3,4});
    assert(hold.hits()==2 && hold.now.count==0 && step.hits()==2 && step.observed_ready==2);
    assert(!pursuit_safe(hold,step) && pursuit_safe(step,hold));
    assert(strike_risk(hold,0)<strike_risk(step,0));
    assert(strike_risk(step,0)<strike_risk(step,1));
    m.casts[0].conditional=true;

    auto waiting=m.evaluate_at(b,{3,4});
    assert(!pursuit_safe(waiting,step));
    m.casts[0].conditional=false;
    m.casts[0].cost=0;
    assert(!pursuit_safe(step,m.evaluate_at(b,{3,4})));
    assert(inner_support(3,2,2,4) && inner_support(4,4,2,4));
    assert(!inner_support(2,3,2,4) && !inner_support(3,4,2,4));
    assert(!inner_support(6,5,2,4) && !inner_support(INT32_MAX,1,2,4));
  }

  {
    assert(forecast_age(3,3)==0 && forecast_age(3,4)==1);
    assert(forecast_age(3,5)<0 && forecast_age(4,3)<0 && forecast_age(-1,1)<0);
    int objects[6]{};
    Identity a{12,objects,objects+1},b{15,objects+2,objects+3},c{14,objects+4,objects+5};
    MultiHits history;
    history.remember(1,objects,3,{a,b});
    history.remember(1,objects,3,{b,c});
    assert(history.paired(1,objects,3,b,a) && history.paired(1,objects,4,a,b));
    assert(!history.paired(1,objects,3,a,c) && !history.paired(1,objects,5,a,b));
    assert(!history.paired(2,objects,3,a,b) && !history.paired(1,objects+1,3,a,b));
    assert(!history.paired(1,objects,3,{12,objects,objects+2},b));

    Board board{};
    board.actor=15;
    board.count=2;
    board.recent_partners=1ull<<11;
    board.units[0]={12,{3,4},{-1,-1},100,6142,true};
    board.units[1]={15,{3,3},{-1,-1},100,7023,true};

    ThreatMap map{};
    map.width=10;
    map.height=10;
    Threat area{{},{3,4},1,10,3,8,false,{4,3},0,false};
    for(int i:{14,15,23,24,25,34,35}) area.cells.words[0]|=1ull<<i;
    map.casts={area};
    map.index_casts();

    auto step=map.evaluate_at(board,{2,3});
    assert(step.paired && !pursuit_safe(step,step));
    assert(!map.evaluate_at(board,{3,3}).paired);
    board.units[0].reserved={8,8};
    assert(map.evaluate_at(board,{2,3}).paired);
    board.units[0].at={8,8};
    board.units[0].reserved={3,4};
    assert(map.evaluate_at(board,{2,3}).paired);
  }

  {
    int objects[8]{};
    Identity a{12,objects,objects+1},b{13,objects+2,objects+3},c{14,objects+4,objects+5},d{15,objects+6,objects+7};
    ReliefBook book{};
    book.advance(3,true);

    std::vector<ReliefBid> bids{{d,100,30,31,31},{b,55,10,5,7},{c,90,20,5,8},{c,90,21,9,9}};
    assert(!assign_relief(book,{12,100,400},a,bids,0));
    assert(!book.reserved(5,0));
    assert(assign_relief(book,{12,100,200},a,bids,0));
    assert(book.jobs[13].step==5 && book.jobs[14].step==9 && !book.jobs[15].target.id);
    assert(!book.available(b,d) && book.reserved(7,14) && !book.reserved(7,13));

    for(int day=3;day<=5;++day) {
      assert(book.jobs[13].first==3);
      book.jobs[13].accepted=true;
      book.advance(day+1,true);
      if(day<5) assert(assign_relief(book,{12,100,200},a,bids,0));
    }

    assert(!book.available(b,a) && book.available(b,d));
    assert(book.available({13,objects+2,objects+1},a));
    book.advance(6,false);
    assert(book.available(b,a));
    book.acted[13]=b;
    assert(!book.available(b,a));
    book.advance(7,false);
    assert(book.available(b,a));

    AiBattleGeometry geo{};
    geo.cells.resize(6);
    for(int i=0;i<6;i++)geo.cells[i].neighbors={i<5?i+1:-1,-1,-1,-1,-1,-1};

    auto paths=[&](int wall,int zoc,int fire) {
      return relief_paths(geo,0,20,[&](int,int i){return i==wall?0:10;},
                          [&](int i){return i==zoc;},[&](int i){return i!=fire;});
    };

    assert(paths(-1,-1,-1)[4].step==2 && paths(-1,-1,-1)[5].step<0);
    assert(paths(-1,1,-1)[3].step==1 && paths(-1,1,-1)[4].step<0);
    assert(paths(2,-1,-1)[3].step<0 && paths(-1,-1,2)[3].step<0);

    // Cross the fire without stopping on it. ZOC makes that tile
    // an overnight stop, so this particular route ceases to be valid.
    assert(paths(-1,-1,1)[4].step==2 && paths(-1,-1,3)[4].step==2);
    assert(paths(-1,1,1)[3].step<0);
  }

  {
    Danger hold{}, step{};
    assert(pursuit_safe(hold,step));
    step.now.count = 2;
    assert(pursuit_safe(hold,step)); // conditional only
    step.ready_hits = 2;
    assert(!pursuit_safe(hold,step));
    hold = step;
    step.now.soldiers = 43500;
    assert(pursuit_safe(hold,step));
    step.next.count = 3;
    assert(!pursuit_safe(hold,step));
    step = hold;
    step.repeat.count = 2;
    assert(!pursuit_safe(hold,step));

    // 1236-38173781. The extra stationary/ready forecast is a
    // tie-breaker between strikes, not an unconditional retreat.
    hold = step = {};
    hold.next.count = step.next.count = 4;
    hold.ready_hits = 4;
    step.ready_hits = step.stationary_hits = 3;
    assert(pursuit_safe(hold,step));  // decision 15
    hold.next.count = step.next.count = 3;
    hold.ready_hits = step.stationary_hits = 2;
    assert(pursuit_safe(hold,step));  // decision 17
    step.now.count = 4;
    assert(!pursuit_safe(hold,step));
  }

  // 31796, first day. The three units are guarding the same outpost.
  // Check the same choice with a confirmed sweep and a missing origin.
  {
    Board b{};
    b.actor = 13;
    b.count = 4;
    b.units[0] = {12, {4,5}, {-1,-1}, 100, 9500, true, false, true};
    b.units[1] = {13, {5,5}, {-1,-1}, 100, 9500, true, false, true};
    b.units[2] = {14, {6,5}, {-1,-1}, 90, 8500, true, false, true};
    b.units[3] = {1, {9,1}, {-1,-1}, 160, 23000, false, false, true};

    Threat shot{{},{5,5},1,23,3,4,false,{5,4},56,true};
    for (int k : {45,55,56,65}) shot.cells.words[k/64] |= 1ull << (k%64);
    ThreatMap map{10,10,{shot}};
    map.index_casts();

    const auto hold = guard_score(b,map,{5,5},55,1,0);
    const auto away = guard_score(b,map,{5,7},57,2,28);
    assert(hold.cluster == 3 && hold.danger.now.soldiers == 27500);
    assert(guard_improves(away,hold) && !guard_improves(hold,away));

    auto isolated = away;
    isolated.nearby = 0;
    assert(!guard_improves(isolated,hold));
    map.casts[0].origin = {7,3};
    assert(match_cast(map.casts,1,23,3,{5,4},{5,5}) == ForecastMatch::origin_missing);
    assert(match_cast(map.casts,1,23,3,{7,3},{5,6}) == ForecastMatch::aim_missing);
    assert(match_cast(map.casts,1,23,3,{7,3},{5,5}) == ForecastMatch::exact);
    assert(match_cast(map.casts,1,10,3,{7,3},{5,5}) == ForecastMatch::tactic_missing);
    map.casts.clear();
    map.index_casts();

    const auto crowded = guard_score(b,map,{5,5},55,1,0);
    assert(!crowded.danger.shared() && crowded.crowded());
    assert(guard_improves(guard_score(b,map,{5,7},57,2,28),crowded));
    b.units[3].at = {4,4};
    b.units[2].at = {8,7};

    const auto need = guard_need(b,b.units[0]);
    assert(need.urgent() && !need.sufficient(59) && need.sufficient(60));
    b.units[2].reserved = {5,5};
    assert(!guard_need(b,b.units[0]).urgent());
    b.units[0].reserved = {3,5};
    assert(!guard_need(b,b.units[0]).urgent());
  }

  // Run 25356. Treat a near-threshold tactic as conditional, with lower
  // priority than a confirmed hit affecting the same number of units.
  assert(forecast_morale(65, 75) && forecast_morale(70, 70));
  assert(!forecast_morale(64, 75) && !forecast_morale(0, 5) && !forecast_morale(99, 101));

  {
    Board b{};
    b.actor = 16;
    b.count = 2;
    b.units[0] = {16, {2, 2}, {-1, -1}, 0, 2172, true};
    b.units[1] = {17, {4, 1}, {-1, -1}, 0, 9000, true};

    Threat shot{{}, {5, 2}, 1, 7, 3, 3, false, {6, 2}, 56, true};
    for (int k : {31, 41, 52}) shot.cells.words[0] |= 1ull << k;
    ThreatMap map{10, 10, {shot}};
    map.index_casts();

    const auto risk = map.evaluate_at(b, {5, 2});
    assert(risk.hits() == 2 && risk.now.conditional && risk.now.soldiers == 11172);
    assert(risk.ready_hits == 0 && risk.key() > map.evaluate_at(b, {2, 2}).key());
    map.casts[0].conditional = false;

    const auto ready = map.evaluate_at(b, {5, 2});
    assert(ready.ready_hits == 2 && ready.key() > risk.key());
    map.casts[0].cost = 0;
    const auto stationary = map.evaluate_at(b, {5, 2});
    assert(stationary.stationary_hits == 2 && stationary.key() > ready.key());
  }

  // Shift a clipped range across both column parities and the map edges.
  {
    AimRings rings;
    rings.include({0, 0}, {0, 2});
    rings.include({0, 0}, {0, 3});

    for (int i = 0; i < 600; ++i) {
      const Point from{i / 20, i % 20};
      std::array<bool, 600> marked{};
      rings.each(from, 30, 20, [&](int k) {
        assert(k >= 0 && k < 600 && !marked[k]);
        marked[k] = true;
      });

      for (int k = 0; k < 600; ++k) {
        const int d = distance(from, {k / 20, k % 20});
        assert(marked[k] == (d == 2 || d == 3));
      }
    }

    AimRings{}.each({0, 0}, 30, 20, [](int) { assert(false); });
  }

  // 33380, day one. Tactic 7 reached two units from 6,2 after moving.
  {
    Board b{};
    b.actor = 16;
    b.count = 3;
    b.units[0] = {16, {2, 2}, {-1, -1}, 0, 9000, true};
    b.units[1] = {17, {4, 1}, {-1, -1}, 0, 8000, true};
    b.units[2] = {18, {6, 2}, {7, 2}, 0, 7000, true};

    Threat shot{{}, {5, 2}, 1, 7, 3, 3, false, {6, 2}, 42};
    ThreatMap map{30, 20, {shot}};
    for (int k : {102, 81, 61})
      map.casts[0].cells.words[k / 64] |= 1ull << (k % 64);
    map.index_casts();
    assert(!map.evaluate_at(b, {2, 2}).shared());

    auto risk = map.evaluate_at(b, {5, 2});
    assert(!risk.now.count && risk.next.count == 2 && risk.next.cost == 42);
    assert(same(risk.next.origin, {6, 2}));
    std::swap(b.units[2].at, b.units[2].reserved);
    risk = map.evaluate_at(b, {5, 2});
    assert(risk.now.count == 2 && !risk.next.count);
    b.units[2].at = {6, 2};
    assert(!map.evaluate_at(b, {5, 2}).shared());
  }

  // Day two, 12 vacated 5,4. Penalize 14 refilling it only while
  // the earlier aim still hits multiple units, even under a tied cast.
  {
    Board b{};
    b.actor = 14;
    b.count = 3;
    b.units[0] = {14, {6, 5}, {-1, -1}, 0, 8500, true};
    b.units[1] = {12, {6, 4}, {-1, -1}, 0, 10500, true};
    b.units[2] = {13, {5, 5}, {-1, -1}, 0, 9500, true};

    Threat shot{{}, {5, 4}, 2, 12, 3, 9, false, {5, 2}, 28};
    for (int k : {54, 64, 55})
      shot.cells.words[k / 64] |= 1ull << (k % 64);
    ThreatMap map{10, 10, {shot}};
    shot.caster = 1;
    shot.tactic = 10;
    shot.origin = {5, 3};
    map.casts.push_back(shot);
    map.index_casts();

    const auto before = map.evaluate_at(b, {5, 4});
    assert(before.now.count == 3 && !before.repeat.count);
    b.avoided.push_back({{5, 4}, {5, 4}, 1, 10});
    const auto after = map.evaluate_at(b, {5, 4});
    assert(after.repeat.count == 3 && after.key() > before.key());
    map.casts.pop_back();
    map.index_casts();

    const auto remaining = map.evaluate_at(b, {5, 4});
    assert(!remaining.repeat.count && remaining.hits() == before.hits());
    assert(remaining.key() < before.key()); // one fewer distinct caster
    map.casts.push_back(map.casts.front());
    map.index_casts();
    assert(map.evaluate_at(b, {5, 4}).key() == remaining.key()); // same caster twice
    b.count = 1;
    assert(!map.evaluate_at(b, {5, 4}).shared());
  }

  // Run 23868, decision 18. A charge aimed at 5,4 is centered one
  // hex farther at 5,5. Both the rejected strike and the post lose four.
  {
    Board b{};
    b.actor = 11;
    b.count = 5;
    b.units[0] = {11, {3, 8}, {4, 5}, 0, 15000, true};
    b.units[1] = {12, {5, 4}, {5, 4}, 0, 5870, true};
    b.units[2] = {13, {5, 5}, {5, 5}, 0, 7724, true};
    b.units[3] = {14, {6, 5}, {3, 5}, 0, 7361, true};
    b.units[4] = {1, {5, 3}, {}, 0, 21246, false};

    ThreatMap map{30, 20, {}};
    Threat cast{{}, {5, 4}, 1, 10, 1, 8};

    auto mark = [&](Point pt) {
      const auto k = map.index(pt);
      cast.cells.words[k / 64] |= 1ull << (k % 64);
    };

    for (Point pt : std::array<Point, 7>{{{4, 4}, {4, 5}, {5, 4}, {5, 5}, {5, 6}, {6, 4}, {6, 5}}})
      mark(pt);
    map.casts.push_back(cast);

    for (Point p : std::array<Point, 2>{{{4, 4}, {4, 5}}}) {
      const auto loss = map.evaluate_at(b, p);
      assert(loss.now.count == 4 && loss.now.soldiers == 35955 && loss.now.tactic == 10);
      assert(loss.next.count == 3 && loss.next.soldiers == 28594);
      assert(loss.key() > map.evaluate_at(b, {3, 8}).key());
    }

    assert(!map.evaluate_at(b, {3, 6}).shared());
    // One aim can be vacated or newly occupied by a planned move.
    b.units[1].at = {3, 2};
    auto risk = map.evaluate_at(b, {4, 5});
    assert(!risk.now.count && risk.next.count == 3);
    b.units[1].reserved = {3, 2};
    assert(!map.evaluate_at(b, {4, 5}).shared());
    assert(map.evaluate_at(b, {5, 4}).now.count == 3);
    map.casts[0].building = true;
    assert(map.evaluate_at(b, {4, 5}).now.count == 3);

    // Two different straight attacks must never be merged into one cast.
    cast.cells = {};
    cast.aim = {5, 5};
    mark({4, 5});
    mark({5, 5});
    map.casts = {cast};
    cast.cells = {};
    cast.aim = {6, 5};
    mark({4, 5});
    mark({6, 5});
    map.casts.push_back(cast);
    assert(map.evaluate_at(b, {4, 5}).now.count == 2);
    mark({29, 19});
    assert(cast.cells.has(599) && !cast.cells.has(600) && !cast.cells.has(-1));
  }

  // Run 5756 (12-13). These are independent snapshots, not a simulation
  // assuming the same enemy actions after an earlier move changes.
  {
    Board t{};
    t.count = 6;
    t.actor = 14;
    t.units[0] = {11,{3,8},{4,4},0,15000,true};
    t.units[1] = {12,{5,4},{5,4},0,7144,true};
    t.units[2] = {13,{5,5},{3,4},0,9500,true};
    t.units[3] = {14,{6,5},{6,5},0,8500,true};
    t.units[4] = {15,{3,7},{6,4},0,10500,true};
    t.units[5] = {1,{5,3},{-1,-1},0,22000,false,true};

    const auto post14 = crowd_at(t,{6,5}), step14 = crowd_at(t,{4,3});
    assert(step14.now.neighbors == 1 && post14.now.neighbors == 1);
    assert(step14.next.neighbors == 3 && post14.next.neighbors == 1);
    assert(step14.future.soldiers == 41144 && post14.future.soldiers == 26144);
    assert(crowd_block(step14,post14,3) == CrowdBlock::projected);
    assert(crowd_block(post14,post14,3) == CrowdBlock::none);
    assert(crowd_block(post14,step14,3) == CrowdBlock::none);
    t.units[5].area = false;
    assert(crowd_block(crowd_at(t,{4,3}),post14,3) == CrowdBlock::none);
    t.units[5].area = true;
    t.actor = 15;
    t.units[1].soldiers = 5486;
    t.units[3] = {14,{4,3},{4,3},0,6650,true};
    t.units[6] = {2,{3,3},{-1,-1},0,11000,false,true};
    t.count = 7;

    const auto post15 = crowd_at(t,{6,4}), step15 = crowd_at(t,{3,4});
    assert(step15.now.neighbors < post15.now.neighbors && step15.next.neighbors > post15.next.neighbors);
    assert(crowd_block(step15,post15,3) == CrowdBlock::conflict);
    t.actor = 11;
    t.units[2].reserved = {2,4};
    t.units[4] = {15,{3,4},{3,4},0,9499,true};

    const auto post11 = crowd_at(t,{4,5}), step11 = crowd_at(t,{4,4});
    assert(crowd_block(step11,post11,3) == CrowdBlock::adjacent);
    assert(crowd_block(step11,post11,1) == CrowdBlock::none);
    auto routes = [](int cell){return cell == 38 ? 5 : cell == 37 ? 4 : 1;};
    auto costs = [](int cell){return cell == 45 ? 42 : cell == 44 ? 56 : cell == 37 ? 14 : 0;};
    auto available = [](int){return true;};
    assert(safe_front_step(100,38,45,44,costs,routes,available)==45);
    assert(safe_front_step(100,38,45,44,costs,routes,[](int i){return i!=45;})==37);
    assert(safe_front_step(100,38,45,44,costs,routes,[](int i){return i==44;})==-1);
    assert(safe_front_step(100,45,45,44,costs,routes,available)==-1);
  }

  // 12-13 cast 11. A post at (6,5) must not hide the actual arrival at (4,3).
  {
    Board turn{};
    turn.actor = 15;
    turn.count = 4;
    turn.units[0] = {15,{7,4},{-1,-1},100,9492,true,false,true};
    turn.units[1] = {14,{7,5},{6,5},100,5958,true,false,true};
    turn.units[2] = {13,{2,4},{2,4},100,9500,true,false,true};
    turn.units[3] = {1,{5,3},{-1,-1},200,22208,false,true,true};

    const Option step{Task::regroup,{3,4},0,0}, post{Task::regroup,{6,4},0,0};
    auto &earlier = turn.units[1];
    earlier.reserved = projected_cell(earlier.at,{6,5},{4,3},false);
    const auto pending = evaluate(turn,step);
    assert(pending.current.neighbors == 1 && pending.projected.neighbors == 2);
    earlier.at = {4,3};
    earlier.reserved = projected_cell(earlier.at,{6,5},{-1,-1},true);

    const auto arrived = evaluate(turn,step);
    assert(arrived.current.neighbors == 2 && arrived.projected.neighbors == 2);
    assert(exposed_power(arrived.current,9492) == 24950);
    assert(std::string_view(risk_change(arrived,evaluate(turn,post))) == "higher");

    // 13 moves last. Only 15 is directly adjacent, but 15 also touches 14.
    turn.actor = 13;
    turn.units[0].at = {3,4};
    turn.units[2].at = {5,5};
    const auto line = largest_cluster(turn,{2,4},false);
    assert(line.center == 15 && line.count == 3 && line.soldiers == 24950);
    assert(largest_cluster(turn,{2,4},true).soldiers == 24950);
    assert(largest_cluster(turn,{8,8},false).count == 0);
    turn.actor = 15;
    assert(same(projected_cell(earlier.at,{6,5},{-1,-1},false),{6,5}));
    turn.units[3].area = false;
    assert(exposed_power(evaluate(turn,step).current,9492) == -1);
    assert(std::string_view(risk_change(evaluate(turn,step),arrived)) == "unknown");
  }

  Board b{};
  b.count = 4;
  b.actor = 7;
  b.budget = 60;
  b.anchor = {4,5};
  b.units[0] = {7,{3,4},{-1,-1},100,9500,true,false,true};
  b.units[1] = {8,{5,5},{5,5},120,9500,true,false,true};
  b.units[2] = {9,{6,5},{6,5},100,8500,true,false,true};
  b.units[3] = {1,{5,4},{-1,-1},150,20000,false,false,true};

  const Option actual{Task::front,{4,5},0,20};
  const Option other{Task::front,{4,6},0,20};
  const auto initial = evaluate(b,actual);
  assert(!initial.current.known() && initial.current.neighbors == 1);
  assert(compare(other,evaluate(b,other),actual,initial) == Verdict::unknown);
  b.units[3].area = true;

  const Board original = b;
  const auto m = evaluate(b,actual);
  assert(m.current.known() && m.current.caster == 1);
  assert(m.current.neighbors == 1 && m.projected.neighbors == 1);
  assert(m.current.nearby_soldiers == 9500);
  assert(distance({4,5},{5,5}) == 1 && distance({4,5},{5,6}) == 1);
  assert(distance({5,5},{4,5}) == 1 && distance({4,5},{4,5}) == 0);
  assert(compare_risk({1,1,2},{2,1,2}) < 0);
  assert(compare_risk({2,1,4},{2,1,2}) < 0);
  assert(compare_risk({1,1,2},{2,1,5}) == 0);

  auto dispersed = m;
  dispersed.current.neighbors = 0;
  assert(compare(other,dispersed,actual,m) == Verdict::better);
  dispersed.formation = 0;

  auto guarded = m;
  guarded.formation = 1;
  assert(compare(other,dispersed,actual,guarded) == Verdict::tradeoff);
  assert(compare(actual,m,actual,m) == Verdict::equal);

  for (int i=0;i<1000;++i) {
    const auto a = evaluate(b,i%2 ? actual : other);
    const auto c = evaluate(b,i%2 ? other : actual);
    const auto &again = i%2 ? a : c;
    assert(again.current.neighbors == m.current.neighbors && again.own == m.own && again.mission == m.mission);
  }

  // Board owns a vector. Compare its values, not allocator pointers or padding.
  assert(original.count == b.count && original.actor == b.actor && original.budget == b.budget &&
         same(original.anchor, b.anchor) && original.partner == b.partner && original.mandatory == b.mandatory &&
         original.regroup == b.regroup && original.avoided.empty() && b.avoided.empty());
  for (std::size_t i = 0; i < b.units.size(); ++i) {
    const auto &before = original.units[i], &after = b.units[i];
    assert(before.id == after.id && same(before.at, after.at) && same(before.reserved, after.reserved) &&
           before.power == after.power && before.soldiers == after.soldiers && before.ally == after.ally &&
           before.area == after.area && before.available == after.available);
  }

  b.units[1].reserved = {10,10};
  assert(evaluate(b,actual).projected.neighbors == 0);
  b.units[1].reserved = actual.cell;
  assert(std::string_view(evaluate(b,actual).reason) == "reserved");
  b = original;
  assert(!evaluate(b,{Task::front,{5,5},0,2}).eligible);
  assert(!evaluate(b,{Task::front,{4,5},0,61}).eligible);
  assert(!evaluate(b,{Task::front,{4,5}}).eligible);
  b.mandatory = true;
  assert(!evaluate(b,{Task::chase,{8,8},1,45}).eligible);
  b.regroup = true;
  assert(!evaluate(b,{Task::chase,{4,5},1,10}).eligible);
  b.mandatory = false;
  b.partner = 8;
  assert(evaluate(b,{Task::cover,{3,5},0,10}).formation == 1);
  assert(evaluate(b,{Task::cover,{1,5},0,10}).formation == 0);

  // Rear unit stays in support range without sharing an adjacent cell.
  b = original;
  b.anchor = {5,5};
  b.partner = 8;
  const Option near_lead{Task::cover,{4,5},0,20};
  const Option spaced{Task::cover,{3,5},0,20};
  const auto together = evaluate(b,near_lead), apart = evaluate(b,spaced);
  assert(together.formation == 1 && apart.formation == 1);
  assert(together.mission == apart.mission);
  assert(safer_post(apart,together));
  assert(compare(spaced,apart,near_lead,together) == Verdict::better);
  assert(prefer(spaced,apart,near_lead,together));
  assert(!prefer(near_lead,together,spaced,apart));

  auto longer = spaced;
  longer.cost += 10;
  assert(compare(longer,evaluate(b,longer),near_lead,together) == Verdict::tradeoff);
  assert(!safer_post(initial,together));
  b.units[2].reserved = spaced.cell;
  assert(!safer_post(evaluate(b,spaced),together));
  b = original;
  b.mandatory = true;
  b.anchor = {5,5};
  assert(!evaluate(b,spaced).eligible);

  Forecast f{};
  assert(std::string_view(match(f,1,{4,5},true)) == "no_decision");
  f.decision = 77;
  f.cell = {4,5};
  f.generation = 2;
  assert(std::string_view(match(f,2,{4,5},true)) == "matched");
  assert(std::string_view(match(f,2,{4,4},true)) == "different_position");
  assert(std::string_view(match(f,3,{4,5},true)) == "reused");
  assert(std::string_view(match(f,2,{4,5},false)) == "reused");
  assert(std::string_view(match(f,2,{-1,-1},true)) == "no_position");

  Coverage coverage;
  coverage.observe(true,false,false);
  coverage.observe(false,true,false);
  coverage.observe(true,true,true);
  coverage.observe(false,true,true);
  assert(coverage.leaders == 2 && coverage.gaps == 1 && coverage.exposed == 1 && coverage.rear == 2);

  LinePower power;
  power.add(5000,true,false,false);
  power.add(3000,false,true,false);
  power.add(2000,false,false,false);
  assert(power.assigned == power.arrived + power.moving + power.unknown);

  ObservedLine line;
  line.update(1,20,10,6,power,true);
  assert(!line.formed && line.line.peak == 0);
  line.update(1,20,10,6,{10000,10000,0,0,true},false);
  line.update(2,20,10,6,{10000,6000,4000,0,true},true);
  assert(line.line.inner_depth == 0);
  line.update(2,20,10,6,{10000,5999,4001,0,true},true);
  assert(line.line.inner_depth != 0);
  line.update(3,20,10,6,power,true);
  assert(line.line.inner_depth != 0);
  line.update(4,20,10,6,power,false);
  assert(!line.formed && !line.line.inner_depth);
  line.update(5,3,10,6,{},false);
  assert(line.line.inner_depth != 0);

  // 12-11 replay, events at mod_manager.log lines 94845 and 94989.
  Impact first, second;
  first.observe(9500,337,true);
  first.observe(9500,0,true);
  first.observe(8500,0,true);
  assert(first.hits == 3 && first.wiped == 2 && first.loss == 27163);
  second.observe(15000,0,true);
  second.observe(337,0,true);
  second.observe(7992,0,true);
  assert(second.hits == 3 && second.wiped == 3 && second.loss == 23329);
  second.observe(100,0,false);
  second.observe(100,100,true);
  second.observe(100,200,true);
  assert(second.missing == 1 && second.wiped == 3 && second.hits == 3 && second.loss == 23329);
  std::puts("battle_ai_planner_tests OK");
}
