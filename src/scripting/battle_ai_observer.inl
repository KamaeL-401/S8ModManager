// Adapter for the pure planner and the developer-mode spacing trial.
namespace battle_journal {
struct Pending {
  void *unit{}, *model{};
  AiBattlePoint from{}, to{};
  std::uint64_t id{};
  int day{};
  bool strike{};
};

struct Assignment {
  std::uint64_t id{};
  void *unit{}, *model{}, *guard{}, *partner{};
  AiBattlePoint from{}, goal{}, anchor{};
  int day{};
  bool lead{};
};

struct State {
  std::array<Pending, 61> pending{};
  std::array<Assignment, 61> assignments{};
  std::array<int, 61> moved_day{};
  std::array<bool, 61> moved{};
  std::array<plan::ObservedLine, 10> lines{};
  std::array<void *, 10> guards{};
};

thread_local State state;

void close_assignment(int number, const char *why) noexcept {
  auto &a = state.assignments[number];
  if (!a.id) return;

  record(L"spacing_end", [&](auto &o) {
    o << L" previous=" << a.id << L" unit=" << number << L" reason=" << why;
  });
  a = {};
}

void reset() noexcept {
  for (int number = 1; number <= 60; ++number) close_assignment(number,"reset");
  for (const auto &p : state.pending)
    if (p.id) record(L"end", [&](auto &o) { o << L" previous=" << p.id << L" reason=reset"; });
  state = {};
  history = {};
}

struct Observation {
  const AiBattleMap &map;
  const AiBattleUnit &self;
  int day;
  plan::Board board{};
  std::array<plan::Option, 128> options{};
  int used{};
  AiBattlePoint destination{-1,-1};
  plan::Option intended{}, alternative{};
  bool planned{}, has_alternative{};
  bool approved{}, strike{}, accepted_strike{}, captured{}, truncated{};
  std::uint64_t previous{};
  std::chrono::steady_clock::time_point started{};
  Observation *parent{};
  static inline thread_local Observation *active{};

  explicit Observation(const AiBattleMap &m, const AiBattleUnit &u, int turn) noexcept
      : map(m), self(u), day(turn), previous(decision), parent(active) {
    active = nullptr;
    decision = 0;
    if (!enabled() || !m.defender || !ai_battle_tactics_enabled.load(std::memory_order_relaxed)) return;

    active = this;
    decision = ++decision_number;
    started = std::chrono::steady_clock::now();
    if (current().sight_set && current().sight != m.full_sight) {
      record(L"invalidate", [](auto &o) { o << L" reason=sight_change"; });
      reset();
    }

    current().sight_set = true;
    current().sight = m.full_sight;
    auto &h = current();

    for (std::size_t i = 0; i < m.unit_count; ++i) {
      const auto &unit = m.units[i];
      const auto id = unit.number;
      if (h.objects[id] == unit.object && h.models[id] == unit.model) continue;

      if (h.objects[id]) {
        close_assignment(id,"reused");
        if (h.area[id].unit != unit.object || h.objects[id] == unit.object) h.area[id] = {};
        h.wiped[id] = 0;
        h.forecasts[id] = {};
        h.observed[id] = h.accepted[id] = {};
        state.moved[id] = false;
      }

      h.objects[id] = unit.object;
      h.models[id] = unit.model;
      ++h.generation[id];
    }

    // A new decision supersedes the old forecast even on an early role return.
    h.forecasts[u.number] = {};
    record(L"begin", [&](auto &o) {
      o << L" day=" << day << L" actor=" << +u.number << L" side=" << +u.side << L" sight=" << m.full_sight
        << L" generation=" << current().generation[u.number] << L" pos=" << u.position.x << L',' << u.position.y
        << L" budget=" << u.movement;
    });

    for (std::size_t i = 0; i < map.unit_count; ++i) {
      const auto &unit = map.units[i];
      auto &p = state.pending[unit.number];
      if (!p.id) continue;

      const bool valid = p.unit == unit.object && p.model == unit.model;
      if (valid && plan::same(unit.position,p.from) && day == p.day && unit.object != u.object) continue;

      h.accepted[unit.number] = {};
      record(L"observed", [&](auto &o) {
        o << L" previous=" << p.id << L" unit=" << +unit.number << L" strike=" << p.strike
          << L" pos=" << unit.position.x << L',' << unit.position.y << L" result="
          << (!valid ? "reused" : plan::same(p.to, unit.position) ? "arrived" :
              plan::same(p.from,unit.position) ? "unconfirmed" : "other_position");
      });
      p = {};
    }
  }

  ~Observation() noexcept {
    if (active == this) {
      if (approved) state.pending[self.number] = {
        self.object,self.model,self.position,destination,decision,day,accepted_strike
      };

      const auto id = decision;
      const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
          std::chrono::steady_clock::now() - started).count();
      record(L"end", [&](auto &o) {
        o << L" id=" << id << L" elapsed_us=" << elapsed << L" approved=" << approved
          << L" captured=" << captured << L" truncated=" << truncated;
      });
    }

    active = parent;
    decision = previous;
  }

  void begin_role() noexcept {
    used = 0;
    planned = has_alternative = false;
    board.anchor = {-1,-1};
    board.partner = 0;
    board.mandatory = board.regroup = false;
    current().forecasts[self.number] = {};

    for (int i = 0; i < board.count; ++i) {
      const auto &u = map.units[i];
      board.units[i].available = !u.stuck() && (u.side != self.side || u.automatic);
    }
  }

  void refresh_posts() noexcept {
    for (int i = 0; i < board.count; ++i) {
      auto &dst = board.units[i];
      if (!dst.ally) continue;

      const auto &u = map.units[i];
      const auto &post = ai_battle_posts[u.number - 1];
      AiBattlePoint cell{-1,-1};
      if (u.automatic && !u.stuck() && post.unit == u.object && post.model == u.model && post.day == day &&
          post.cell >= 0 && static_cast<std::size_t>(post.cell) < map.geometry->cells.size())
        cell = map.geometry->cells[post.cell].point;

      const auto &p = state.pending[u.number];
      const bool pending = p.id && p.day == day && p.unit == u.object && p.model == u.model;
      dst.reserved = plan::projected_cell(u.position,cell,pending ? p.to : AiBattlePoint{-1,-1},
                                        state.moved[u.number] && state.moved_day[u.number] == day);
    }
  }

  void applied(AiBattlePoint from, void *guard) noexcept {
    close_assignment(self.number,"replaced");
    void *partner = nullptr;
    for (int i = 0; i < board.count; ++i)
      if (board.units[i].id == board.partner) partner = map.units[i].object;

    state.assignments[self.number] = {
      decision,self.object,self.model,guard,partner,from,
                                      alternative.cell,board.anchor,day,board.mandatory
    };

    intended = alternative;
    has_alternative = false;
    refresh_posts();
    auto &f = current().forecasts[self.number];
    f.cell = intended.cell;
    f.risk = plan::evaluate(board,intended).current;
  }

  void observe_assignment(const AiBattleUnit &u) noexcept {
    auto &a = state.assignments[u.number];
    if (!a.id || state.pending[u.number].id) return;

    const auto &p = ai_battle_posts[u.number-1];
    if (a.unit != u.object || a.model != u.model || p.unit != u.object || p.model != u.model ||
        p.guard != a.guard || p.cell != map.geometry->find(a.goal)) {
      close_assignment(u.number,"reassigned");
      return;
    }

    const bool arrived = plan::same(u.position,a.goal);
    if (!arrived && u.object != self.object && day == a.day) return;

    const auto *pair = a.partner ? map.find(a.partner) : nullptr;
    const bool support = !a.partner || (pair && pair->side == u.side && plan::distance(pair->position,u.position) <= 2);
    const bool lane = a.anchor.x >= 0 && plan::distance(u.position,a.anchor) <= (a.lead ? 1 : 2);
    const auto here = plan::crowd_at(board,u.position);
    const auto old = plan::crowd_at(board,a.from);
    const bool safer = here.now.known() && !old.conflict &&
        plan::compare_risk(here.now,old.now) < 0 && here.group.soldiers <= old.group.soldiers;
    record(L"spacing_outcome", [&](auto &o) {
      o << L" previous=" << a.id << L" unit=" << +u.number << L" day=" << day
        << L" goal=" << a.goal.x << L',' << a.goal.y << L" actual=" << u.position.x << L',' << u.position.y
        << L" arrived=" << arrived << L" spacing_result="
        << (!here.now.known() || old.conflict ? "unknown" : safer ? "safer" : "unchanged_or_worse")
        << L" support=" << support << L" lane=" << lane << L" mission=" << (arrived && lane && support);
    });
    if (arrived || day != a.day) close_assignment(u.number,arrived ? "arrived" : "expired");
  }

  void begin_turn() noexcept {
    board = {};
    captured = true;
    auto &h = current();
    board.actor = self.number;
    board.budget = self.movement;

    for (std::size_t i = 0; i < map.unit_count; ++i) {
      const auto &u = map.units[i];
      auto &dst = board.units[board.count++];
      dst.id = u.number;
      dst.at = u.position;
      dst.ally = u.side == self.side;
      dst.power = u.strength;
      dst.soldiers = u.soldiers;
      dst.available = !u.stuck() && (!dst.ally || u.automatic);

      const auto &known = current().area[u.number];
      dst.area = !dst.ally && known.unit == u.object && known.cast != 0;
      if (dst.area) record(L"threat", [&](auto &o) {
        o << L" unit=" << +u.number << L" cast=" << known.cast << L" tactic=" << known.tactic
          << L" generation=" << current().generation[u.number] << L" pos=" << u.position.x << L',' << u.position.y;
      });
      const auto &old = h.observed[u.number];

      if (dst.ally && old.decision && old.day == day && !plan::same(old.cell,u.position)) {
        state.moved[u.number] = true;
        state.moved_day[u.number] = day;
      }
    }

    refresh_posts();
    // Re-evaluate earlier actors too: a later ally can turn a safe tile into a cluster.
    for (int i = 0; i < board.count; ++i) {
      const auto &u = board.units[i];
      if (!u.ally) continue;

      board.actor = u.id;
      observe_assignment(map.units[i]);
      const auto here = plan::evaluate(board,{plan::Task::hold,u.at,0,0});
      const auto future = plan::same(u.at,u.reserved) ? here :
          plan::evaluate(board,{plan::Task::hold,u.reserved,0,0});
      h.observed[u.id] = {decision,h.generation[u.id],u.at,here.current,day};
      if (h.accepted[u.id].decision)
        h.accepted[u.id] = {decision,h.generation[u.id],u.reserved,future.current,day};

      const auto group = plan::largest_cluster(board,u.at,false);
      const auto next_group = plan::largest_cluster(board,u.reserved,true);
      record(L"turn_risk", [&](auto &o) {
        o << L" day=" << day << L" unit=" << u.id << L" actor=" << +self.number
          << L" generation=" << h.generation[u.id] << L" cell=" << u.at.x << L',' << u.at.y
          << L" projected_cell=" << u.reserved.x << L',' << u.reserved.y
          << L" pending=" << state.pending[u.id].id
          << L" moved=" << (state.moved[u.id] && state.moved_day[u.id] == day)
          << L" caster=" << here.current.caster << L" range=" << here.current.range
          << L" neighbors=" << here.current.neighbors << L" exposed_soldiers="
          << plan::exposed_power(here.current,u.soldiers)
          << L" projected_caster=" << future.projected.caster << L" projected_range=" << future.projected.range
          << L" projected=" << future.projected.neighbors
          << L" projected_soldiers=" << plan::exposed_power(future.projected,u.soldiers)
          << L" center=" << group.center << L" cluster_units=" << group.count << L" cluster_soldiers=" << group.soldiers
          << L" projected_center=" << next_group.center << L" projected_units=" << next_group.count
          << L" projected_cluster=" << next_group.soldiers;
      });
    }

    board.actor = self.number;
  }

  // A unit can be assigned a post during another unit's decision. Inspect
  // the proposal before the assignment, even if its own turn is much later.
  void preview_post(int number, AiBattlePoint at) noexcept {
    if (!captured) return;
    refresh_posts();

    for (int i = 0; i < board.count; ++i) {
      const auto &unit = board.units[i];
      if (!unit.ally || unit.id != number) continue;

      const auto actor = board.actor;
      board.actor = number;
      const auto hold = plan::largest_cluster(board,unit.at,false);
      const auto step = plan::largest_cluster(board,at,false);
      const auto future = plan::largest_cluster(board,at,true);
      const auto risk = plan::evaluate(board,{plan::Task::front,at}).current;
      board.actor = actor;
      record(L"post_risk", [&](auto &o) {
        o << L" actor=" << actor << L" unit=" << number << L" cell=" << at.x << L',' << at.y
          << L" caster=" << risk.caster << L" range=" << risk.range << L" neighbors=" << risk.neighbors
          << L" hold_cluster=" << hold.soldiers << L" center=" << step.center
          << L" cluster_units=" << step.count << L" cluster_soldiers=" << step.soldiers
          << L" projected_center=" << future.center << L" projected_units=" << future.count
          << L" projected_cluster=" << future.soldiers << L" applied=0";
      });
      break;
    }
  }

  void accept(AiBattlePoint at) noexcept {
    approved = true;
    destination = at;
    accepted_strike = strike;
    auto &h = current();
    const auto m = plan::evaluate(board,{plan::Task::hold,at,0,0});
    h.accepted[self.number] = {decision,h.generation[self.number],at,m.current,day};
  }

  void check_step(AiBattlePoint at, const wchar_t *stage) const noexcept {
    const int cell = map.geometry->find(at);
    if (cell < 0) return;

    const auto base = planned ? intended : plan::Option{plan::Task::hold,self.position,0,0};
    auto option = base;
    const auto post = plan::evaluate(board,base);
    const auto cost = map.routes[self.number-1].value(cell,false);
    const auto origin = option.cell;
    option.cell = at;
    option.cost = plan::same(self.position,at) ? 0 : cost == INT32_MAX ? -1 : cost;

    const auto step = plan::evaluate(board,option);
    const auto group = plan::largest_cluster(board,at,false);
    const auto projected = plan::largest_cluster(board,at,true);
    const auto verdict = plan::compare(option,step,base,post);
    record(L"step_risk", [&](auto &o) {
      o << L" stage=" << stage << L" unit=" << +self.number << L" planned=" << planned
        << L" post=" << origin.x << L',' << origin.y << L" cell=" << at.x << L',' << at.y
        << L" change=" << plan::risk_change(step,post) << L" cost=" << option.cost
        << L" reason=" << step.reason << L" post_reason=" << post.reason
        << L" compare=" << plan::verdict_names[int(verdict)] << L" mission=" << step.mission
        << L" formation=" << step.formation << L" own=" << step.own << L" enemy=" << step.enemy
        << L" center=" << group.center << L" cluster_units=" << group.count << L" cluster_soldiers=" << group.soldiers
        << L" projected_center=" << projected.center << L" projected_units=" << projected.count
        << L" projected_cluster=" << projected.soldiers
        << L" hold_cluster=" << plan::largest_cluster(board,self.position,false).soldiers
        << L" post_cluster=" << plan::largest_cluster(board,origin,false).soldiers
        << L" post_projected_cluster=" << plan::largest_cluster(board,origin,true).soldiers
        << L" caster=" << step.current.caster << L" range=" << step.current.range
        << L" neighbors=" << step.current.neighbors << L" projected=" << step.projected.neighbors
        << L" post_exposed=" << plan::exposed_power(post.current,self.soldiers)
        << L" post_projected=" << plan::exposed_power(post.projected,self.soldiers)
        << L" step_exposed=" << plan::exposed_power(step.current,self.soldiers)
        << L" step_projected=" << plan::exposed_power(step.projected,self.soldiers);
      if (has_alternative) {
        const auto alt = plan::evaluate(board,alternative);
        o << L" alternative=" << alternative.cell.x << L',' << alternative.cell.y
          << L" alt_cluster=" << plan::largest_cluster(board,alternative.cell,false).soldiers
          << L" alt_exposed=" << plan::exposed_power(alt.current,self.soldiers)
          << L" alt_projected=" << plan::exposed_power(alt.projected,self.soldiers);
      }

      o << L" applied=0";
    });
  }

  // A geometric preview only. The game still checks terrain and movement.
  void preview_strikes(int radius, int reach) const noexcept {
    if (!planned || self.stuck()) return;

    const auto p = intended.cell;
    if (map.geometry->find(p) < 0) return;

    for (int x = p.x-radius; x <= p.x+radius; ++x)
      for (int y = p.y-radius; y <= p.y+radius; ++y) {
        const AiBattlePoint at{x,y};
        if (map.geometry->find(at) < 0 || plan::distance(p,at) > radius) continue;

        bool attack = false, occupied = false;
        for (int i = 0; i < board.count; ++i) {
          const auto &u = board.units[i];
          occupied |= u.id != board.actor && plan::same(u.at,at);
          attack |= !u.ally && plan::distance(u.at,at) <= reach;
        }

        if (attack && !occupied) check_step(at,L"preview");
      }
  }

  void front(const AiBattleRegion &guard, const AiBattleDefenseLine &live, int nearest, int outer,
             bool bypassed, bool pending, bool hold, bool engaged, bool pack,
             const AiBattleUnit *reserve, const AiBattleUnit *second) noexcept {
    plan::LinePower power;
    plan::Coverage coverage;
    board.regroup = live.inner_depth != 0;
    board.anchor = guard.center;

    for (std::size_t i = 0; i < map.unit_count; ++i) {
      const auto &u = map.units[i];
      const auto &r = ai_battle_roles[u.number - 1];
      const auto &post = ai_battle_posts[u.number - 1];
      if (&u == reserve || &u == second) board.units[i].available = false;

      if (u.side == self.side && u.automatic && post.unit == u.object && post.model == u.model &&
          post.guard == guard.building && post.day == day && post.cell >= 0) {
        const auto *leader = map.find(post.leader);
        bool leader_here = false;
        if (leader) {
          const auto &other = ai_battle_posts[leader->number - 1];
          leader_here = other.unit == leader->object && other.model == leader->model &&
                        other.guard == post.guard && other.center == post.center && other.day == day &&
                        other.cell >= 0 && map.geometry->find(leader->position) == other.cell;
        }

        coverage.observe(post.leader == u.object, map.geometry->find(u.position) == post.cell, leader_here);
      }

      if (u.side != self.side || !u.automatic || ai_battle_is_cavalry(u) || r.unit != u.object ||
          r.model != u.model || r.guard != guard.building || !r.fronting) continue;

      const bool valid = post.unit == u.object && post.model == u.model && post.guard == guard.building &&
                         ai_battle_keep_post(post.day,day,true) && post.cell >= 0;
      const auto &p = state.pending[u.number];
      power.add(u.strength,valid && map.geometry->find(u.position) == post.cell,
                p.id && !p.strike && p.unit == u.object && p.model == u.model, valid && post.leader == u.object);
    }

    std::size_t slot = 0;
    while (slot < map.region_count && map.regions[slot].building != guard.building) ++slot;
    if (slot >= map.region_count) return;

    auto &shadow = state.lines[slot];
    if (state.guards[slot] != guard.building) {
      shadow = {};
      state.guards[slot] = guard.building;
    }

    shadow.update(day,bypassed ? std::min(nearest,outer - 1) : nearest,outer,guard.core_radius + 1,power,pending);
    record(L"line", [&](auto &o) {
      o << L" day=" << day << L" guard=" << guard.center.x << L',' << guard.center.y << L" bypass=" << bypassed
        << L" leaders=" << coverage.leaders << L" gaps=" << coverage.gaps
        << L" rear=" << coverage.rear << L" exposed=" << coverage.exposed
        << L" nearest=" << nearest << L" outer=" << outer << L" pending=" << pending
        << L" assigned=" << power.assigned << L" arrived=" << power.arrived << L" moving=" << power.moving
        << L" unknown=" << power.unknown << L" live_peak=" << live.peak << L" live_depth=" << live.inner_depth
        << L" shadow_peak=" << shadow.line.peak << L" shadow_depth=" << shadow.line.inner_depth
        << L" hold=" << hold << L" contact=" << engaged << L" pack=" << pack
        << L" reserve=" << (reserve ? +reserve->number : 0) << L" second=" << (second ? +second->number : 0);
    });
  }

  void add(plan::Task task, int cell, int target = 0, int cost = -1, bool spacing = false) noexcept {
    if (!captured || cell < 0 || static_cast<std::size_t>(cell) >= map.geometry->cells.size()) return;

    if (used == static_cast<int>(options.size())) {
      truncated = true;
      return;
    }

    const auto at = map.geometry->cells[cell].point;
    if (plan::same(at,self.position)) cost = 0;
    else if (cost < 0) {
      cost = map.routes[self.number - 1].value(cell,false);
      if (cost == INT32_MAX) cost = -1;
    }
    for (int i = 0; i < used; ++i) {
      auto &prior = options[i];
      if (prior.task == task && prior.target == target && plan::same(prior.cell,at)) {
        prior.spacing |= spacing;
        if (prior.cost < 0) prior.cost = cost;
        return;
      }
    }
    options[used++] = {task,at,target,cost,true,spacing};
  }

  void compare(const AiBattleRole &role, bool countering, bool pack) noexcept {
    using enum plan::Task;
    const auto *enemy = map.find(role.target);
    if (enemy && !board.regroup && !role.hold) {
      // Compare keeping a previously assigned post with leaving to attack.
      const auto &existing = ai_battle_posts[self.number - 1];
      if (existing.unit == self.object && existing.model == self.model && existing.day == day &&
          existing.guard == role.guard && existing.cell >= 0)
        add(plan::Task::front,existing.cell);
      else
        add(hold,map.geometry->find(self.position));
    }

    const auto task = enemy ? (countering ? plan::Task::counter : pack && !role.breakthrough ? chase : intercept) :
                      role.fronting ? (board.regroup ? regroup : plan::Task::front) : role.hold ? hold : recover;
    const auto point = enemy ? role.destination : role.fronting ? role.front : self.position;
    const auto &post = ai_battle_posts[self.number - 1];
    if (post.unit == self.object && post.model == self.model && post.day == day && post.guard == role.guard) {
      if (post.center >= 0 && static_cast<std::size_t>(post.center) < map.geometry->cells.size())
        board.anchor = map.geometry->cells[post.center].point;
      board.mandatory = post.leader == self.object;

      for (int i = 0; i < board.count; ++i) {
        const auto &other = map.units[i];
        const auto &pair = ai_battle_posts[other.number - 1];
        if (other.object != self.object && pair.unit == other.object && pair.model == other.model &&
            pair.day == day && pair.guard == post.guard && pair.leader == post.leader)
          board.partner = other.number;
      }
    }

    // Resolve the observed reservations once. Never mutate the game's post table.
    refresh_posts();
    const int target = enemy ? enemy->number : 0;
    if (enemy && board.anchor.x < 0) board.anchor = self.position;
    if (!enemy && role.fronting && plan::same(point,self.position)) add(hold,map.geometry->find(self.position));
    add(task,map.geometry->find(point),target);
    if (role.fronting && board.partner && !board.mandatory)
      for (int i = 0; i < used; ++i)
        if (options[i].task == plan::Task::front) options[i].task = cover;

    const auto selected = task == plan::Task::front && board.partner && !board.mandatory ? cover : task;
    plan::Option actual{selected,point,target,-1};

    for (int i = 0; i < used; ++i)
      if (options[i].task == selected && options[i].target == target && plan::same(options[i].cell,point)) {
        actual = options[i];
        break;
      }

    // A role switch back to a building has no known movement endpoint yet.
    if (selected == recover) actual.cost = -1;
    const auto baseline = plan::evaluate(board,actual);
    intended = actual;
    planned = selected != recover && map.geometry->find(point) >= 0;

    constexpr const wchar_t *names[]{L"hold",L"front",L"regroup",L"cover",L"counter",L"chase",L"intercept",L"recover"};
    int improvements = 0, safer = 0;
    plan::Option preferred{};
    plan::Measures preferred_score{};

    for (int i = 0; i < used; ++i) {
      const auto &c = options[i];
      const bool live = c.task == selected && c.target == target && plan::same(c.cell,point);
      const auto m = live ? baseline : plan::evaluate(board,c);
      const auto verdict = plan::compare(c,m,actual,baseline);
      improvements += verdict == plan::Verdict::better;

      const bool improves = c.spacing && !live && verdict == plan::Verdict::better &&
                            c.task == selected && plan::safer_post(m,baseline);
      bool safer_here = improves;
      if (improves) {
        const auto proposed = plan::largest_cluster(board,c.cell,true);
        const auto assigned = plan::largest_cluster(board,point,true);
        safer_here = proposed.count <= assigned.count && proposed.soldiers <= assigned.soldiers;
      }

      if (safer_here && (!safer || plan::prefer(c,m,preferred,preferred_score))) {
        preferred = c;
        preferred_score = m;
      }

      safer += safer_here;
      record(L"candidate", [&](auto &o) {
        o << L" task=" << names[int(c.task)] << L" target=" << c.target << L" cell=" << c.cell.x << L',' << c.cell.y
          << L" live=" << live << L" spacing=" << c.spacing << L" safer=" << safer_here
          << L" cluster_veto=" << (improves && !safer_here)
          << L" mission=" << m.mission << L" formation=" << m.formation << L" own=" << m.own << L" enemy=" << m.enemy
          << L" cost=" << (live ? actual.cost : c.cost) << L" caster=" << m.current.caster << L" range="
          << m.current.range
          << L" neighbors=" << m.current.neighbors << L" projected=" << m.projected.neighbors
          << L" risk=";
        if (m.current.known()) o << m.current.neighbors << L'/' << (1+m.current.range);
        else o << L"unknown";
        o << L" nearby=" << m.current.nearby_soldiers << L" projected_soldiers=" << m.projected.nearby_soldiers
          << L" reason=" << m.reason << L" compare=" << plan::verdict_names[int(verdict)];
      });
    }

    has_alternative = safer != 0;
    alternative = preferred;
    if (safer) record(L"spacing_plan", [&](auto &o) {
      o << L" live=" << point.x << L',' << point.y << L" proposed=" << preferred.cell.x << L',' << preferred.cell.y
        << L" live_cost=" << actual.cost << L" proposed_cost=" << preferred.cost
        << L" live_risk=" << baseline.projected.neighbors << L'/' << 1 + baseline.projected.range
        << L" proposed_risk=" << preferred_score.projected.neighbors << L'/' << 1 + preferred_score.projected.range
        << L" live_exposed=" << plan::exposed_power(baseline.current,self.soldiers)
        << L" live_projected=" << plan::exposed_power(baseline.projected,self.soldiers)
        << L" proposed_exposed=" << plan::exposed_power(preferred_score.current,self.soldiers)
        << L" proposed_projected=" << plan::exposed_power(preferred_score.projected,self.soldiers)
        << L" applied=0";
    });
    auto &h = current();

    if (selected != recover && point.x >= 0 && point.y >= 0 && baseline.eligible) {
      h.forecasts[self.number] = {
        decision,h.generation[self.number],point,baseline.current,day,safer,
                                  board.mandatory,board.partner != 0
      };
    }

    record(L"selected", [&](auto &o) {
      o << L" task=" << names[int(selected)] << L" target=" << target << L" cell=" << point.x << L',' << point.y
        << L" anchor=" << board.anchor.x << L',' << board.anchor.y << L" partner=" << board.partner
        << L" better=" << improvements << L" safer=" << safer << L" reason=" << baseline.reason;
    });
  }
};
} // namespace battle_journal
