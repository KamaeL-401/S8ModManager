#pragma once

#include "battle_ai_geometry.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <tuple>

namespace s8::battle_compare {

// Read-only inputs. No game objects, path queries or random numbers.
using Point = AiBattlePoint;
inline bool same(Point a, Point b) { return a.x == b.x && a.y == b.y; }

// An observed move this day supersedes a stale formation post. A pending
// destination is only a projection until a later snapshot confirms it.
inline Point projected_cell(Point here, Point post, Point pending, bool moved) {
  if (pending.x >= 0) return pending;
  return moved || post.x < 0 ? here : post;
}

inline int distance(Point a, Point b) {
  const int x = a.x - b.x;
  const int y = a.y - (a.x + 1) / 2 - (b.y - (b.x + 1) / 2);
  return std::max({std::abs(x), std::abs(y), std::abs(x + y)});
}

struct Unit {
  int id{};
  Point at{}, reserved{-1, -1};
  std::int64_t power{};
  unsigned soldiers{};
  bool ally{}, area{}, available{};
};

struct AvoidedAim {
  Point cell, aim;
  int caster{}, tactic{};
};

// Battle state, independent of developer logging. Keep individual pairs
// so that a later hit on B/C does not create an imaginary A/C pair.
struct Identity {
  int id{};
  const void *object{}, *model{};
  bool operator==(const Identity &) const = default;
};

// First observation establishes the roster. Later arrivals are eligible
// on arrival and once more the next day, including a reused unit slot.
struct ArrivalRoster {
  std::array<Identity,60> seen{};
  std::array<int,60> peak_soldiers{};
  int day=-1;
  bool sight{};
  std::uint64_t joined{}, retained{};

  void begin(int today,bool full) {
    if (today<day || sight!=full) *this={};
    if (day!=today) {
      retained=day>=0 && today-day==1 ? joined : 0;
      joined=0;
    }

    sight=full;
  }

  void observe(Identity who,int soldiers=0) {
    if (who.id<1 || who.id>60 || !who.object || !who.model) return;

    auto &old=seen[who.id-1];
    if (day>=0 && old!=who) {
      const auto bit=1ull<<(who.id-1);
      retained&=~bit;
      joined|=bit;
    }

    auto &peak=peak_soldiers[who.id-1];
    peak=old==who ? std::max(peak,soldiers) : soldiers;
    old=who;
  }

  bool vulnerable(Identity who,int soldiers) const {
    if (who.id<1 || who.id>60 || soldiers<=0) return false;
    return soldiers<=1500 || (seen[who.id-1]==who && soldiers<=peak_soldiers[who.id-1]/4);
  }

  bool delayed(Identity who,int today) const {
    return day==today && who.id>=1 && who.id<=60 && seen[who.id-1]==who &&
           (retained & (1ull<<(who.id-1)));
  }

  bool fresh(Identity who,int today) const {
    return day==today && who.id>=1 && who.id<=60 && seen[who.id-1]==who &&
           (joined & (1ull<<(who.id-1)));
  }
};

// Pick a fixed roster once per battle day. A revoked sortie cannot be
// refilled by later activations or by units reusing a dead unit's slot.
struct RaidBid {
  Identity key;
  int steps;
  std::int64_t power;
  bool enemy, eligible;
};

struct RaidPlan {
  int day{}, count{}, kept{};
  const void *camp{};
  std::array<Identity,2> members{};
  std::array<int,2> goals{-1,-1};
  std::int64_t sent{}, reserve{}, opposition{};
  const wchar_t *reason{L"reserve"};

  int slot(Identity key) const {
    for (int i=0; i<count; ++i) if (members[i]==key) return i;
    return -1;
  }

  void update(int today,const void *base,bool danger,const std::vector<RaidBid> &bids) {
    const bool fresh = day!=today;
    if (fresh) {
      *this={};
      day=today;
      camp=base;
    }

    int total=0;
    std::int64_t power=0;
    std::vector<const RaidBid*> pool;

    for (const auto &b:bids) if (!b.enemy && b.power>0) {
      ++total;
      power+=b.power;
      if (b.eligible && b.steps!=INT32_MAX) pool.push_back(&b);
    }

    kept=total;
    reserve=power;
    sent=opposition=0;
    if (danger || camp!=base) {
      count=0;
      reason=L"recall";
      return;
    }

    if (!fresh && !count) return;

    const int limit=std::min(2,total/3);
    auto commit=[&](const RaidBid &a,const RaidBid *b) {
      int size=b ? 2 : 1;
      if (size>limit) return false;

      auto sum=a.power+(b ? b->power : 0);
      if (sum>power-sum) return false;

      auto arrival=b ? std::max(a.steps,b->steps) : a.steps;
      std::int64_t defense=0;
      for (const auto &e:bids)
        if (e.enemy && e.steps<=arrival) defense+=e.power;
      if (sum<=defense) return false;

      count=size;
      members[0]=a.key;
      if (b) members[1]=b->key;
      kept=total-size;
      sent=sum;
      reserve=power-sum;
      opposition=defense;
      reason=L"assigned";

      return true;
    };

    if (!fresh) {
      const RaidBid *live[2]{};
      for (auto *b:pool) if (int i=slot(b->key); i>=0) live[i]=b;
      if (!live[0] || (count==2 && !live[1]) || !commit(*live[0],live[1])) {
        count=0;
        reason=L"revoked";
      }

      return;
    }

    if (!limit || pool.empty()) return;

    std::ranges::sort(pool,[](auto a,auto b) {
      if (a->steps!=b->steps) return a->steps<b->steps;
      if (a->power!=b->power) return a->power>b->power;
      return a->key.id<b->key.id;
    });
    for (auto *a:pool) if (commit(*a,nullptr)) return;
    if (limit==2)
      for (std::size_t j=1;j<pool.size();++j)
        for (std::size_t i=0;i<j;++i) if (commit(*pool[i],pool[j])) return;
    reason=L"insufficient";
  }
};

struct MultiHits {
  struct Pair { Identity a,b; int day; };
  std::vector<Pair> pairs;
  std::uint64_t session{};
  const void *root{};

  void clear() {
    pairs.clear();
    root = nullptr;
  }

  void remember(std::uint64_t id,const void *battle,int day,const std::vector<Identity> &survivors) {
    if (!battle || day < 1 || survivors.size() < 2) return;

    if (session != id || root != battle) clear();
    session = id;
    root = battle;
    std::erase_if(pairs,[&](const Pair &p){ return p.day > day || day - p.day > 1; });

    for (auto a = survivors.begin(); a != survivors.end(); ++a)
      for (auto b = a+1; b != survivors.end(); ++b) {
        if (a->id == b->id) continue;
        const auto it = std::find_if(pairs.begin(),pairs.end(),[&](const Pair &p){
          return (p.a.id == a->id && p.b.id == b->id) || (p.a.id == b->id && p.b.id == a->id);
        });
        if (it != pairs.end()) *it = {*a,*b,day};
        else pairs.push_back({*a,*b,day});
      }
  }

  bool paired(std::uint64_t id,const void *battle,int day,Identity a,Identity b) const {
    if (id != session || battle != root || !battle) return false;
    return std::any_of(pairs.begin(),pairs.end(),[&](const Pair &p){
      return day >= p.day && day - p.day <= 1 && ((p.a == a && p.b == b) || (p.a == b && p.b == a));
    });
  }
};

struct Board {
  std::array<Unit, 60> units{};
  int count{}, actor{}, budget{};
  Point anchor{-1, -1};
  int partner{};
  bool mandatory{}, regroup{};
  std::vector<AvoidedAim> avoided;
  std::uint64_t recent_partners{};
  int commander{};
  // Posts without an accepted movement are soft forecasts. Still rank
  // them, but never let them alone deny an otherwise legal strike.
  std::uint64_t tentative{};

  void keep_confirmed_positions() {
    for (int i=0;i<count;++i)
      if (unconfirmed(units[i].id)) units[i].reserved=units[i].at;
    tentative=0;
  }

  bool unconfirmed(int id) const { return id>=1 && id<=60 && (tentative & (1ull<<(id-1))); }
  bool partner_hit(int id) const { return id >= 1 && id <= 60 && (recent_partners & (1ull << (id-1))); }
};

// Estimate only. Never change a unit or an actual cast's requirements.
inline bool forecast_morale(int morale, int required) {
  constexpr int allowance = 10;
  return morale > 0 && required > 0 && required <= 100 && required <= morale + allowance;
}

// PK uses 600 bits in ten words. A mask is one cast at ONE aim, never
// the union of every possible aim, caster or alternative tactic.
struct TileMask {
  std::array<std::uint64_t, 10> words{};
  bool has(int i) const { return i >= 0 && i < 600 && ((words[i / 64] >> (i % 64)) & 1u); }

  void merge(const TileMask &other) {
    for (unsigned i = 0; i < words.size(); ++i)
      words[i] |= other.words[i];
  }
};

static_assert(sizeof(TileMask) == 0x50);

// One mask per origin for single-target tactics. Keep these out of
// the multi-hit index, including when no area tactics are available.
struct SingleRange {
  TileMask aims;
  Point origin{};
  int caster{}, tactic{}, rank{}, height{};
  bool stationary{}, conditional{};

  bool covers(Point at) const {
    return at.x>=0 && at.y>=0 && at.y<height && aims.has(at.x*height+at.y);
  }
};

// The unit whose assignment expired may not be the one whose
// movement table PK currently exposes. Validate on its own turn.
struct Reassignment {
  Identity unit{};
  const void *guard{};
  int day=-1, released=-1;

  bool pending(Identity who,const void *home,int today) const {
    return released>=0 && unit==who && guard==home && today>=day && today-day<=1;
  }
};

// Advance only once per observed day. Never discard a post on the
// strength of repeated callbacks or an uncompleted move.
struct PostProgress {
  Identity unit{};
  const void *guard{};
  int cell=-1, day=-1, best=INT32_MAX, stalled=0;

  bool update(Identity who,const void *home,int slot,int today,int gap,bool busy) {
    if (unit!=who || guard!=home || cell!=slot || today<day || today>day+1 || busy || gap<=0) {
      *this={who,home,slot,today,gap,0};
      return false;
    }

    if (gap<best) {
      best=gap;
      stalled=0;
    }
    else if (today!=day) ++stalled;

    day=today;
    return stalled>=2;
  }
};

struct Threat {
  TileMask cells;
  Point aim;
  int caster{}, tactic{}, rank{}, pattern{};
  bool building{};
  Point origin{-1, -1};
  int cost{};
  bool conditional{};
};

// Keep the original PK mask at the current position. Only extrapolate
// its effective hex rings (including bonuses) for hypothetical positions.
struct AimRings {
  int near_radius = INT32_MAX, far_radius = -1;

  void include(Point from, Point aim) {
    const int d = distance(from, aim);
    near_radius = std::min(near_radius, d);
    far_radius = std::max(far_radius, d);
  }

  template<class Visit>
  void each(Point from, int width, int height, Visit visit) const {
    for (int x = std::max(0, from.x - far_radius); x <= std::min(width - 1, from.x + far_radius); ++x) {
      const int dx = x - from.x;
      const int center = from.y - (from.x + 1) / 2 + (x + 1) / 2;
      const int lo = std::max(0, center - far_radius - std::min(dx, 0));
      const int hi = std::min(height - 1, center + far_radius - std::max(dx, 0));
      for (int y = lo; y <= hi; ++y)
        if (distance(from, {x, y}) >= near_radius)
          visit(x * height + y);
    }
  }
};

struct HitGroup {
  int count{};
  std::int64_t soldiers{};
  int caster{}, tactic{};
  Point aim{-1, -1}, origin{-1, -1};
  int cost{};
  bool conditional{};

  auto key() const { return std::pair{count, soldiers}; }
};

struct Danger {
  HitGroup now{}, next{}, repeat{};
  // Distinguish a cast already in range from one needing movement or morale.
  // Count each enemy once regardless of how many hypothetical paths it has.
  int ready_hits{}, stationary_hits{};
  // Current allies can still be hit even if their planned posts are safe.
  int observed_ready{}, observed_stationary{};
  std::uint64_t casters{};
  bool paired{}, includes_commander{};

  int hits() const { return std::max(now.count, next.count); }

  const HitGroup &worst() const {
    return next.key() > now.key() ? next : now;
  }

  auto key() const {
    // A pending move must not make an observed four-unit hit look safe.
    return std::tuple{std::tuple{hits(), paired, repeat.count > 1}, ready_hits, stationary_hits,
                      std::popcount(casters), worst().soldiers, now.key(), next.key()};
  }

  bool shared() const { return now.count > 1 || next.count > 1; }
};

// Same maximum hit count can conceal an actual pair replacing a
// hypothetical pair. Never rely on a post the other unit has not reached.
inline bool worsens_observed(const Danger &hold, const Danger &step) {
  if (!step.shared() || step.hits() != hold.hits()) return false;
  return std::tuple{step.now.count,step.observed_ready,step.observed_stationary} >
         std::tuple{hold.now.count,hold.observed_ready,hold.observed_stationary};
}

// Number and readiness of exposed units precede target score. No damage
// estimate or enemy stat is used as an absolute veto.
inline auto strike_risk(const Danger &d,int neighbors) {
  return std::tuple{d.hits(),d.now.count,d.observed_ready,d.observed_stationary,
                    d.ready_hits,d.stationary_hits,std::popcount(d.casters),d.shared() ? neighbors : 0};
}

inline bool pursuit_safe(const Danger &hold, const Danger &step) {
  if (!step.shared()) return true;
  if (step.paired || step.repeat.count >= 2) return false;
  if (!hold.shared()) return step.hits() == 2 && !step.ready_hits;

  return step.hits() <= hold.hits() && !worsens_observed(hold,step);
}

// Only for a ranked attack from a reachable cell. Never relax an approach,
// a formation order, or the dispersal rule for a pair previously hit together.
enum class StrikeChoice { normal, equal, ranged_pair, projected_only, reject };

inline StrikeChoice strike_choice(const Danger &hold,const Danger &step,bool ranged,int neighbors) {
  if (pursuit_safe(hold,step)) return StrikeChoice::normal;
  if (step.paired || step.repeat.count>=2) return StrikeChoice::reject;
  if (hold.shared() && step.hits()==hold.hits() && step.ready_hits<=hold.ready_hits &&
      step.stationary_hits<=hold.stationary_hits && step.observed_stationary<=hold.observed_stationary)
    return StrikeChoice::equal;

  // Shooting from range may expose a pair, never a fresh three-unit group.
  // Avoid bunching up for a stationary cast, or pulling the chief into it.
  if (ranged && !hold.shared() && step.hits()==2 && !step.includes_commander &&
      (!step.stationary_hits || !neighbors)) return StrikeChoice::ranged_pair;

  return StrikeChoice::reject;
}

// Preserve progress toward the post while preferring a buffer against
// stronger visible enemies. This is local pressure, not a cast forecast.
inline auto commander_risk(const Board &board,Point at,std::int64_t strength) {
  int adjacent=0, close=0;
  std::int64_t pressure=0;

  for (int i=0;i<board.count;++i) {
    const auto &u=board.units[i];
    if (u.ally || !u.available || u.power<=strength) continue;

    const int gap=distance(at,u.at);
    if (gap>2) continue;

    adjacent+=gap<=1;
    ++close;
    pressure+=u.power;
  }

  return std::tuple{adjacent,close,pressure};
}

struct ThreatMap {
  int width{}, height{};
  std::vector<Threat> casts;
  std::vector<SingleRange> singles;

  auto single_pressure(Point at) const {
    std::uint64_t now=0, mobile=0, future=0;
    for (const auto &s:singles) {
      if (s.caster<1 || s.caster>60 || !s.covers(at)) continue;
      auto &mask=s.conditional ? future : s.stationary ? now : mobile;
      mask|=1ull<<(s.caster-1);
    }

    return std::tuple{std::popcount(now),std::popcount(mobile & ~now),
                      std::popcount(future & ~(now|mobile))};
  }

  std::vector<std::vector<unsigned>> by_cell;
  std::uint64_t special_seen{};
  bool special_ready{};

  // A soft formation preference only. Never enter this in the area masks.
  int water_crowd(bool water,int neighbors) const {
    return special_ready && water ? neighbors : 0;
  }

  void index_casts() {
    by_cell.assign(width * height, {});
    for (unsigned i = 0; i < casts.size(); ++i) {
      const auto &words = casts[i].cells.words;
      for (unsigned w = 0; w < words.size(); ++w) {
        for (auto bits = words[w]; bits; bits &= bits - 1) {
          const unsigned cell = w * 64 + std::countr_zero(bits);
          if (cell < by_cell.size())
            by_cell[cell].push_back(i);
        }
      }
    }
  }

  int index(Point at) const {
    return at.x >= 0 && at.y >= 0 && at.x < width && at.y < height ? at.x * height + at.y : -1;
  }

  Danger evaluate_at(const Board &board, Point at, bool confirmed_only=false) const {
    Danger result;
    const int actor_cell = index(at);
    if (actor_cell < 0) return result;

    const auto visit = [&](const Threat &cast) {
      // A unit-targeted attack needs a recipient at the aim. Re-evaluate
      // this after moving the actor, even if the old aim becomes empty.
      bool now_aim = cast.building, next_aim = cast.building;
      bool now_blocked = false, next_blocked = false;
      HitGroup now{}, next{};
      bool now_pair = false, next_pair = false, chief_now = false, chief_next = false;

      for (int i = 0; i < board.count; ++i) {
        const auto &u = board.units[i];
        if (!u.ally || !u.soldiers)
          continue;

        const Point a = u.id == board.actor ? at : u.at;
        const Point b = u.id == board.actor || u.reserved.x < 0 ||
                        (confirmed_only && board.unconfirmed(u.id)) ? a : u.reserved;
        now_blocked |= same(a, cast.origin);
        next_blocked |= same(b, cast.origin);
        now_aim |= same(a, cast.aim);
        next_aim |= same(b, cast.aim);

        if (cast.cells.has(index(a))) {
          chief_now |= u.id == board.commander;
          now_pair |= board.partner_hit(u.id);
          ++now.count;
          now.soldiers += u.soldiers;
        }

        if (cast.cells.has(index(b))) {
          chief_next |= u.id == board.commander;
          next_pair |= board.partner_hit(u.id);
          ++next.count;
          next.soldiers += u.soldiers;
        }
      }

      const auto update = [&](HitGroup &best, HitGroup hit, bool legal) {
        if (!legal || hit.count <= 1) return;

        hit = {hit.count, hit.soldiers, cast.caster, cast.tactic, cast.aim, cast.origin, cast.cost, cast.conditional};
        if (!cast.conditional) {
          if (&best == &result.now) {
            result.observed_ready = std::max(result.observed_ready,hit.count);
            if (!cast.cost) result.observed_stationary = std::max(result.observed_stationary,hit.count);
          }

          result.ready_hits = std::max(result.ready_hits, hit.count);
          if (!cast.cost) result.stationary_hits = std::max(result.stationary_hits, hit.count);
        }

        if (cast.caster >= 1 && cast.caster <= 60)
          result.casters |= std::uint64_t{1} << (cast.caster - 1);
        if (hit.key() > best.key() || (hit.key() == best.key() &&
            std::pair{hit.conditional, hit.cost} < std::pair{best.conditional, best.cost}))
          best = hit;
        for (const auto &old : board.avoided)
          if (same(at, old.cell) && same(cast.aim, old.aim) && cast.caster == old.caster &&
              cast.tactic == old.tactic && hit.key() > result.repeat.key())
            result.repeat = hit;
      };

      result.includes_commander |= (chief_now && now_aim && !now_blocked && now.count>1) ||
                                   (chief_next && next_aim && !next_blocked && next.count>1);
      result.paired |= (now_pair && now_aim && !now_blocked && now.count > 1) ||
                       (next_pair && next_aim && !next_blocked && next.count > 1);
      update(result.now, now, now_aim && !now_blocked);
      update(result.next, next, next_aim && !next_blocked);
    };

    if (by_cell.empty()) {
      for (const auto &cast : casts)
        if (cast.cells.has(actor_cell)) visit(cast);
    } else {
      for (auto i : by_cell[actor_cell]) visit(casts[i]);
    }

    return result;
  }
};

// Only a ranked strike may discount unapproved posts. Recompute the
// entire mask, since the original aim may be empty or a caster blocked.
inline StrikeChoice ranked_strike(const ThreatMap &map,const Board &board,Point at,
                                  const Danger &hold,const Danger &step,bool ranged,int neighbors) {
  if (board.tentative && step.shared() && step.now.count<2) {
    const auto actual=map.evaluate_at(board,at,true);
    if (!actual.shared()) return StrikeChoice::projected_only;
  }

  return strike_choice(hold,step,ranged,neighbors);
}

enum class Task { hold, front, regroup, cover, counter, chase, intercept, recover };

struct Option {
  Task task{};
  Point cell{};
  int target{}, cost{-1};
  // An unverified path cannot be promoted as a feasible alternative.
  bool eligible = true;
  bool spacing = false;
};

struct Exposure {
  int neighbors{}, caster{}, range{-1};
  std::int64_t nearby_soldiers{};
  // Known caster with zero neighbors is distinct from no known caster.
  bool known() const { return range >= 0; }
};

struct Measures {
  Exposure current{}, projected{};
  std::int64_t own{}, enemy{};
  int formation{-1}, mission{-1};
  const char *reason = "ok";
  bool eligible = true;
};

struct Cluster {
  int center{}, count{};
  std::int64_t soldiers{};
};

// A last mover can close a three-unit line while touching just one ally.
// Check each possible friendly center within one hex of the proposed cell.
inline Cluster largest_cluster(const Board &b, Point at, bool projected) {
  const auto location = [&](const Unit &u) {
    return u.id == b.actor ? at : projected && u.reserved.x >= 0 ? u.reserved : u.at;
  };

  Cluster best;
  for (int i = 0; i < b.count; ++i) {
    const auto &center = b.units[i];
    if (!center.ally || distance(location(center),at) > 1) continue;

    Cluster group{center.id};
    for (int j = 0; j < b.count; ++j) {
      const auto &u = b.units[j];
      if (!u.ally || distance(location(center),location(u)) > 1) continue;

      ++group.count;
      group.soldiers += u.soldiers;
    }

    if (group.count > 1 && (group.soldiers > best.soldiers ||
        (group.soldiers == best.soldiers && group.center < best.center))) best = group;
  }

  return best;
}

// Soldiers exposed together, including the actor. No damage model or
// tactic footprint is assumed. Unknown caster is distinct from zero risk.
inline std::int64_t exposed_power(const Exposure &e, unsigned soldiers) {
  return !e.known() ? -1 : e.neighbors ? e.nearby_soldiers + soldiers : 0;
}

inline void count_exposure(Exposure &e, const Unit &unit, Point at, Point cell) {
  const int d = distance(at, cell);
  if (unit.ally && d == 1) {
    ++e.neighbors;
    e.nearby_soldiers += unit.soldiers;
  }

  if (!unit.ally && unit.area && (!e.known() || d < e.range || (d == e.range && unit.id < e.caster))) {
    e.range = d;
    e.caster = unit.id;
  }
}

inline Measures evaluate(const Board &b, const Option &o) {
  Measures m;
  // Preserve current and projected occupancy separately. Do not count the mover twice.
  bool occupied = false, reserved = false;
  const bool anchored = b.anchor.x >= 0;
  const int gap = anchored ? distance(o.cell, b.anchor) : -1;
  m.mission = anchored ? (gap == 0 ? 2 : gap <= 1 ? 1 : 0) : -1;

  for (int i = 0; i < b.count; ++i) {
    const auto &u = b.units[i];
    if (u.id == b.actor) {
      m.own += u.power;
      continue;
    }

    const auto projected = u.ally && u.reserved.x >= 0 ? u.reserved : u.at;
    occupied |= same(u.at, o.cell);
    reserved |= u.ally && same(projected, o.cell);
    count_exposure(m.current, u, u.at, o.cell);
    count_exposure(m.projected, u, projected, o.cell);

    // Local pressure proxy, not a claim that another unit can move this turn.
    if (distance(u.at, o.cell) <= 3 && u.available)
      (u.ally ? m.own : m.enemy) += u.power;
    if (u.ally && u.id == b.partner)
      m.formation = distance(projected, o.cell) <= 2 ? 1 : 0;
  }

  // Within support range, standing immediately next to the lead is not a bonus.
  if ((o.task == Task::cover || o.task == Task::regroup) && !b.mandatory &&
      m.formation == 1 && anchored && gap <= 2)
    m.mission = 1;
  if (!o.eligible) m.reason = "policy";
  else if (occupied) m.reason = "occupied";
  else if (reserved) m.reason = "reserved";
  else if (o.cost < 0) m.reason = "no_path_data";
  else if (o.cost > b.budget) m.reason = "out_of_reach";
  else if (b.mandatory && (!anchored || gap > 1)) m.reason = "lane_gap";
  else if (b.regroup && o.task == Task::chase) m.reason = "regroup";
  else return m;
  m.eligible = false;

  return m;
}

inline int compare_risk(const Exposure &a, const Exposure &b) {
  return a.neighbors * (1 + b.range) - b.neighbors * (1 + a.range);
}

// Compare a detour with the assigned post, using one location per ally in
// each snapshot. Include a cluster centered on a later actor, not just self.
struct Crowd {
  Exposure now{}, next{};
  Cluster group{}, future{};
  bool conflict{};
};

inline Crowd crowd_at(const Board &b, Point at) {
  Crowd c;
  for (int i = 0; i < b.count; ++i) {
    const auto &u = b.units[i];
    if (u.id == b.actor) continue;

    const auto next = u.ally && u.reserved.x >= 0 ? u.reserved : u.at;
    c.conflict |= same(u.at,at) || same(next,at);
    count_exposure(c.now,u,u.at,at);
    count_exposure(c.next,u,next,at);
  }

  c.group = largest_cluster(b,at,false);
  c.future = largest_cluster(b,at,true);
  return c;
}

// Guard duty is mandatory. The caller admits only reachable cells in
// this garrison's core. Density is a fallback, never a claimed cast.
struct GuardScore {
  Danger danger{};
  int cluster{}, projected{}, nearby{}, cover{}, depth{}, cost{}, cell{-1};
  std::int64_t own{}, enemy{};

  bool crowded() const { return cluster >= 3 || projected >= 3; }

  auto safety() const {
    return std::tuple{danger.key(), std::max({2, cluster, projected}), std::max(2, cluster)};
  }

  auto order() const {
    return std::tuple{safety(), -int(cover != 0), -int(nearby != 0), enemy, -own, cost, depth, cell};
  }
};

inline GuardScore guard_score(const Board &board, const ThreatMap &risk, Point at, int cell, int depth, int cost) {
  GuardScore score{};
  score.danger = risk.evaluate_at(board, at);
  score.depth = depth;
  score.cost = cost;
  score.cell = cell;

  for (int i = 0; i < board.count; ++i) {
    const auto &u = board.units[i];
    if (!u.soldiers) continue;

    const auto here = u.id == board.actor ? at : u.at;
    const auto next = u.id == board.actor || u.reserved.x < 0 ? here : u.reserved;
    if (u.available && distance(here, at) <= 3)
      (u.ally ? score.own : score.enemy) += u.power;
    if (!u.ally) continue;

    if (u.id != board.actor && u.available && distance(here, at) <= 2 && distance(next, at) <= 2)
      ++score.nearby;
    const bool current = distance(here, at) <= 1, future = distance(next, at) <= 1;
    if (!current && !future) continue;

    int n = 0, m = 0;
    for (int k = 0; k < board.count; ++k) {
      const auto &v = board.units[k];
      if (!v.ally || !v.soldiers) continue;

      const auto a = v.id == board.actor ? at : v.at;
      const auto b = v.id == board.actor || v.reserved.x < 0 ? a : v.reserved;
      n += current && distance(here, a) <= 1;
      m += future && distance(next, b) <= 1;
    }

    score.cluster = std::max(score.cluster, n);
    score.projected = std::max(score.projected, m);
  }

  return score;
}

inline bool guard_improves(const GuardScore &next, const GuardScore &hold) {
  if (next.danger.now.count > hold.danger.now.count || next.danger.next.count > hold.danger.next.count ||
      (hold.nearby && !next.nearby) || (next.enemy > hold.enemy && (!next.cover || next.own < next.enemy)) ||
      next.safety() > hold.safety())
    return false;
  return next.safety() < hold.safety() || (next.cover && !hold.cover && !next.danger.shared() && !next.crowded());
}

// Immediate support only. A committed helper's projected cell counts
// once, so a later unit does not add the same strength again.
struct GuardNeed {
  int ally{};
  std::int64_t own{}, enemy{};
  bool urgent() const { return own > 0 && enemy * 2 >= own * 3; }
  bool sufficient(std::int64_t helper) const { return urgent() && own + helper >= enemy; }

  bool precedes(const GuardNeed &other) const {
    if (!other.ally) return true;
    const auto lhs = enemy * other.own, rhs = other.enemy * own;
    return lhs > rhs || (lhs == rhs && ally < other.ally);
  }
};

inline GuardNeed guard_need(const Board &board, const Unit &ally) {
  GuardNeed need{ally.id};
  if (!ally.ally || !ally.soldiers || ally.id == board.actor ||
      (ally.reserved.x >= 0 && !same(ally.at, ally.reserved))) return need;

  need.own = ally.power;
  for (int k = 0; k < board.count; ++k) {
    const auto &v = board.units[k];
    if (v.id == board.actor || v.id == ally.id || !v.available || !v.soldiers) continue;

    const auto pt = v.ally && v.reserved.x >= 0 ? v.reserved : v.at;
    if (distance(ally.at, pt) == 1)
      (v.ally ? need.own : need.enemy) += v.power;
  }

  return need;
}

// On an inner line support is a same-turn rotation. A unit already
// inside the core must stay there. Outside helpers may only move inward
// or laterally, within the current defensive depth.
inline bool inner_support(int start,int end,int core,int depth) {
  if (depth <= 0 || start < 0 || start == INT32_MAX || end < 0 || end > depth) return false;
  return end <= (start <= core ? core : start);
}

struct ReliefJob {
  Identity helper{}, target{};
  int first{}, step = -1, goal = -1;
  bool accepted{}, arrived{};
};

struct ReliefBook {
  int day{};
  bool sight{};
  std::array<ReliefJob,61> jobs{}, prior{};
  std::array<Identity,61> acted{};

  void advance(int today,bool full) {
    if (day == today && sight == full) return;

    prior = {};
    if (day+1 == today && sight == full)
      for (int i=1; i<=60; ++i)
        if (jobs[i].accepted) prior[i] = jobs[i];
    jobs = {};
    acted = {};
    day = today;
    sight = full;
  }

  int first_day(Identity helper, Identity target) const {
    const auto &last = prior[helper.id];
    return last.helper == helper && last.target == target ? last.first : day;
  }

  bool available(Identity helper, Identity target) const {
    return !jobs[helper.id].target.id && acted[helper.id] != helper &&
           day - first_day(helper,target) < 3;
  }

  bool reserved(int cell, int except) const {
    for (const auto &job : jobs)
      if (job.target.id && job.helper.id != except && (job.goal == cell || job.step == cell)) return true;
    return false;
  }
};

struct ReliefBid {
  Identity helper{};
  std::int64_t power{};
  int cost{}, step{}, goal{};
};

// Earliest arrival in two movement budgets. A zone of control consumes
// the rest of a turn. The first endpoint, not a distant goal, goes to PK.
struct ReliefPath {
  int cost = INT32_MAX, step = -1;
};

template<class Cost,class Controlled,class Endpoint>
std::vector<ReliefPath> relief_paths(const AiBattleGeometry &geo,int start,int budget,
                                     Cost cost,Controlled controlled,Endpoint endpoint) {
  std::vector<ReliefPath> path(geo.cells.size());
  if (start < 0 || budget <= 0 || budget > 65535) return path;

  using Entry = std::pair<int,int>;
  const auto greater = [](Entry a,Entry b){return a>b;};
  std::vector<Entry> open{{0,start}};
  path[start].cost = 0;

  while (!open.empty()) {
    std::pop_heap(open.begin(),open.end(),greater);
    const auto [spent,i] = open.back();
    open.pop_back();
    if (spent != path[i].cost || spent >= 2*budget) continue;

    const bool stop = i != start && controlled(i);
    if (stop && spent > budget) continue;

    for (int j : geo.cells[i].neighbors) {
      if (j < 0 || j == start) continue;

      const int price = cost(i,j);
      if (price <= 0 || price > budget) continue;

      const bool overnight = spent <= budget && (stop || spent+price > budget);
      if (overnight && (i == start || !endpoint(i))) continue;

      const int arrival = (overnight ? budget : spent) + price;
      if (arrival > budget*2 || arrival >= path[j].cost) continue;

      path[j] = {arrival,overnight ? i : spent > budget ? path[i].step : j};
      open.emplace_back(arrival,j);
      std::push_heap(open.begin(),open.end(),greater);
    }
  }

  return path;
}

// Tentative assignments are all released when even parity is impossible.
// A helper is counted once even when several destinations qualify.
inline bool assign_relief(ReliefBook &book, GuardNeed need, Identity target,
                          std::vector<ReliefBid> &bids, std::int64_t assigned) {
  if (!need.urgent() || need.ally != target.id) return false;

  std::sort(bids.begin(),bids.end(),[](const auto &a,const auto &b){
    return std::tuple{a.cost,a.helper.id,a.step,a.goal} < std::tuple{b.cost,b.helper.id,b.step,b.goal};
  });
  std::vector<int> added;
  auto total = need.own + assigned;

  for (const auto &bid : bids) {
    if (total * 5 >= need.enemy * 6) break;
    if (!book.available(bid.helper,target) || book.reserved(bid.step,0) || book.reserved(bid.goal,0)) continue;

    book.jobs[bid.helper.id] = {bid.helper,target,book.first_day(bid.helper,target),bid.step,bid.goal};
    total += bid.power;
    added.push_back(bid.helper.id);
  }

  if (total >= need.enemy) return true;

  for (int i : added) book.jobs[i] = {};
  return false;
}

inline int forecast_age(int previous, int today) {
  return previous > 0 && today >= previous && today - previous <= 1 ? today - previous : -1;
}

enum class ForecastMatch { unavailable, tactic_missing, origin_missing, aim_missing, exact };

inline ForecastMatch match_cast(const std::vector<Threat> &casts, int caster, int tactic, int rank,
                                Point origin, Point aim,const std::vector<SingleRange> &singles={}) {
  auto result = ForecastMatch::tactic_missing;
  for (const auto &s:singles) {
    if (s.caster!=caster || s.tactic!=tactic || s.rank!=rank) continue;

    result=std::max(result,ForecastMatch::origin_missing);
    if (!same(s.origin,origin)) continue;
    if (s.covers(aim)) return ForecastMatch::exact;

    result=ForecastMatch::aim_missing;
  }

  for (const auto &cast : casts) {
    if (cast.caster != caster || cast.tactic != tactic || cast.rank != rank) continue;

    result = std::max(result, ForecastMatch::origin_missing);
    if (!same(cast.origin, origin)) continue;
    if (same(cast.aim, aim)) return ForecastMatch::exact;

    result = ForecastMatch::aim_missing;
  }

  return result;
}

enum class CrowdBlock { none, conflict, adjacent, projected, cluster };
inline constexpr const wchar_t *block_names[]{L"none", L"reserved", L"adjacent", L"projected", L"cluster"};

inline CrowdBlock crowd_block(const Crowd &step, const Crowd &post, int radius) {
  if (!step.now.known() || step.now.range > radius) return CrowdBlock::none;
  if (step.conflict) return CrowdBlock::conflict;
  if (step.now.neighbors > post.now.neighbors) return CrowdBlock::adjacent;
  if (step.next.neighbors > post.next.neighbors || step.next.nearby_soldiers > post.next.nearby_soldiers)
    return CrowdBlock::projected;
  if (step.group.count > post.group.count || step.future.count > post.future.count ||
      step.future.soldiers > post.future.soldiers) return CrowdBlock::cluster;

  return CrowdBlock::none;
}

// The move table belongs to this action. Do not dispatch a second native
// command after a rejection, even if another tile looks reachable.
template<class Cost, class Distance, class Safe>
int safe_front_step(int count, int start, int target, int blocked, Cost cost, Distance distance_to, Safe safe) {
  return ai_battle_front_step(count,start,target,[&](int cell) {
    if (cell == blocked || cell == start) return 0;
    const int spent = cost(cell);
    return spent > 0 && safe(cell) ? spent : 0;
  },distance_to);
}

inline const char *risk_change(const Measures &step, const Measures &post) {
  if (!step.current.known() || !post.current.known() ||
      !step.projected.known() || !post.projected.known()) return "unknown";

  const auto now = compare_risk(step.current,post.current);
  const auto next = compare_risk(step.projected,post.projected);
  const bool up = now > 0 || next > 0 || step.current.nearby_soldiers > post.current.nearby_soldiers ||
                  step.projected.nearby_soldiers > post.projected.nearby_soldiers;
  const bool down = now < 0 || next < 0 || step.current.nearby_soldiers < post.current.nearby_soldiers ||
                    step.projected.nearby_soldiers < post.projected.nearby_soldiers;

  return up && down ? "tradeoff" : up ? "higher" : down ? "lower" : "equal";
}

enum class Verdict { excluded, unavailable, unknown, tradeoff, equal, better, worse };
inline constexpr const wchar_t *verdict_names[]{L"excluded",L"no_baseline",L"unknown",L"tradeoff",L"equal",
    L"better",L"worse"};

inline Verdict compare(const Option &option, const Measures &a, const Option &actual, const Measures &b) {
  if (!a.eligible) return Verdict::excluded;
  if (!b.eligible) return Verdict::unavailable;
  if (!a.current.known() || !b.current.known() || a.mission < 0 || b.mission < 0 ||
      (a.formation < 0) != (b.formation < 0) || !a.own || !b.own)
    return Verdict::unknown;

  // Compare ratios without imposing weights or a switching threshold.
  const double lhs = double(a.enemy) / double(a.own), rhs = double(b.enemy) / double(b.own);
  const std::array values{a.mission - b.mission, a.formation - b.formation, actual.cost - option.cost,
                          int(lhs < rhs) - int(lhs > rhs), compare_risk(b.current, a.current),
                          compare_risk(b.projected, a.projected)};

  const bool up = *std::max_element(values.begin(), values.end()) > 0;
  const bool down = *std::min_element(values.begin(), values.end()) < 0;
  if (up && down) return Verdict::tradeoff;
  if (up) return Verdict::better;

  return down ? Verdict::worse : Verdict::equal;
}

struct LinePower {
  std::int64_t assigned{}, arrived{}, moving{}, unknown{};
  bool leader_present{};
  // Keep the exact-post statistic comparable across builds. A local defense
  // needs a second defender physically in support range, not a planned move.
  std::int64_t available{},supported{};

  void observe_local(std::int64_t power,bool in_place) {
    available+=power;
    if (in_place) supported+=power;
  }

  int local_percent() const {return available>0 ? int(supported*100/available) : -1;}

  void add(std::int64_t power, bool arrived_here, bool advancing, bool leader) {
    assigned += power;
    (arrived_here ? arrived : advancing ? moving : unknown) += power;
    leader_present |= arrived_here && leader;
  }
};

// A spacing alternative must leave the same lane defended. It cannot buy safety
// by exposing the rear unit, increasing local pressure or moving farther.
inline bool safer_post(const Measures &candidate, const Measures &live) {
  if (!candidate.eligible || !live.eligible || !live.current.known() || !candidate.current.known())
    return false;

  const int now = compare_risk(candidate.current, live.current);
  const int next = compare_risk(candidate.projected, live.projected);
  return now <= 0 && next <= 0 && (now < 0 || next < 0) &&
         candidate.current.nearby_soldiers <= live.current.nearby_soldiers &&
         candidate.projected.nearby_soldiers <= live.projected.nearby_soldiers;
}

// Only applied after both alternatives dominate the live placement.
inline bool prefer(const Option &a, const Measures &ma, const Option &b, const Measures &mb) {
  if (int cmp = compare_risk(ma.projected,mb.projected)) return cmp < 0;
  if (int cmp = compare_risk(ma.current,mb.current)) return cmp < 0;
  return std::tie(a.cost,a.cell.x,a.cell.y) < std::tie(b.cost,b.cell.x,b.cell.y);
}

// Keep the position that was actually proposed. Compare only against the
// pre-cast position. Neither a reservation nor a successful move proves arrival.
struct Forecast {
  std::uint64_t decision{};
  unsigned generation{};
  Point cell{-1,-1};
  Exposure risk{};
  int day{}, safer{};
  bool lead{}, paired{};
};

inline const char *match(const Forecast &f, unsigned generation, Point at, bool same_entity) {
  if (!f.decision) return "no_decision";
  if (!same_entity || f.generation != generation) return "reused";
  if (at.x < 0 || at.y < 0) return "no_position";
  if (!same(f.cell, at)) return "different_position";

  return "matched";
}

struct Coverage {
  int leaders{}, gaps{}, exposed{}, rear{};

  void observe(bool lead, bool here, bool leader_here) {
    if (lead) {
      ++leaders;
      if (!here) ++gaps;
    } else if (here) {
      ++rear;
      if (!leader_here) ++exposed;
    }
  }
};

struct ObservedLine {
  AiBattleDefenseLine line{};
  bool formed{};

  void update(int day, int nearest, int outer, int inner, const LinePower &power, bool pending) {
    formed |= power.leader_present;
    const bool was_inner = line.inner_depth != 0;
    line.update(day, nearest, outer, inner, formed ? power.arrived : 0, pending);
    if (was_inner && !line.inner_depth) formed = false;
  }
};

enum class DefensePhase { deploy, hold, regroup, last_stand };

inline const wchar_t *phase_name(DefensePhase phase) {
  switch (phase) {
    case DefensePhase::hold: return L"hold";
    case DefensePhase::regroup: return L"regroup";
    case DefensePhase::last_stand: return L"last_stand";
    default: return L"deploy";
  }
}

// Outer defense (deploy/hold) and inner defense (regroup/last stand).
// Only a leader physically reaching its post arms the 60% collapse test.
// A landing changes lane selection, never the right to attack or assist.
struct DefenseOperation {
  ObservedLine live{};
  AiBattleDefenseLine assigned_baseline{};
  DefensePhase phase=DefensePhase::deploy;
  // The outer peak is frozen after withdrawal. Keep an independent
  // denominator for the current recovery, including a direct siege.
  std::int64_t recovery_peak{};
  int recovery_day=-1, recovery_percent=-1, calm_since=-1;
  int local_percent=-1;

  bool needs_rally() const {
    const int coverage=local_percent>=0 ? local_percent : recovery_percent;
    return coverage>=0 && coverage<60;
  }

  int day=-1;
  bool sight{};

  void update(int today,bool full,int nearest,int outer,int core,const LinePower &power,
              bool advancing,bool bypass,bool critical) {
    if (today<day || sight!=full) *this={};
    day=today;
    sight=full;
    const int adjusted=bypass ? std::min(nearest,outer-1) : nearest;
    assigned_baseline.update(today,adjusted,outer,core+1,power.assigned,advancing);

    const bool recovering=live.line.inner_depth!=0;
    const int distance=critical ? std::min(adjusted,core) : adjusted;
    const bool quiet=recovering && !bypass && !critical && distance>=std::min(outer,core+4);
    if (!quiet) calm_since=-1;
    else if (calm_since<0) calm_since=today;

    // One quiet day to regroup below 60%. A destroyed contingent must
    // never keep the remaining defenders locked to the inner line.
    local_percent=power.local_percent();
    const bool rebuild=quiet && calm_since==today &&
        (local_percent>=0 ? local_percent<60 : power.arrived*100<recovery_peak*60);
    live.update(today,distance,outer,core+1,power,advancing || rebuild);
    if (live.line.inner_depth) {
      if (!recovering) recovery_day=today;
      recovery_peak=std::max(recovery_peak,power.arrived);
      recovery_percent=recovery_peak ? int(power.arrived*100/recovery_peak) : -1;
    } else {
      recovery_peak=0;
      recovery_day=recovery_percent=calm_since=-1;
    }

    if (critical) phase=DefensePhase::last_stand;
    else if (live.line.inner_depth) phase=DefensePhase::regroup;
    else phase=live.formed ? DefensePhase::hold : DefensePhase::deploy;
  }

  bool inner() const { return phase==DefensePhase::regroup || phase==DefensePhase::last_stand; }
  bool emergency() const { return phase==DefensePhase::last_stand; }
  bool allow_pack() const { return phase==DefensePhase::hold; }

  int relief_radius(bool underpowered,int core) const {
    if (!inner()) return 0;
    return emergency() || underpowered ? core : live.line.inner_depth;
  }
};

inline bool defense_step(int core,int start,int end) {
  if (core<=0) return true;
  return end>=0 && end!=INT32_MAX && (end<=core || (start>core && end<start));
}

// One sideways contact is allowed outside a threatened core only to
// break a real shared hit. All normal moves still close on the guard.
inline bool escape_contact(int core,int from,int to,int last,int day,bool exposed) {
  return exposed && core>0 && from!=INT32_MAX && from>core && to==from &&
         (last<0 || day>last+1);
}

// Compare actual support before distance. A safe step toward the guard
// remains possible even if a complete pair cannot yet be formed.
inline auto return_score(int support,int neighbors,int depth,int gap,int cost,int cell) {
  return std::tuple{int(support==0),neighbors,depth,gap,cost,cell};
}

struct Impact {
  int hits{}, wiped{}, missing{};
  std::int64_t loss{};

  void observe(unsigned before, unsigned after, bool found) {
    if (!found) {
      ++missing;
      return;
    }

    if (after >= before) return;

    ++hits;
    wiped += after == 0;
    loss += before - after;
  }
};
} // namespace s8::battle_compare
