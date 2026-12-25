"""Summarize battle_ai_compare.log[.1] without counting an exit as a second hit."""
import argparse
from collections import Counter, defaultdict
import json
from math import ceil
from pathlib import Path
import re


def summarize(lines):
    events, alternatives, reasons, blocked, outcomes = (Counter() for _ in range(5))
    burns, raids, special = Counter(), Counter(), Counter()
    raid_days = defaultdict(set)
    phases, transitions, landed, deployment = (Counter() for _ in range(4))
    landing_decisions = set()
    strike_choices, commander_steps = Counter(), Counter()
    followups, rallies = {}, {}
    chosen, accepted, returns = {}, {}, {}
    tactics = defaultdict(Counter)
    ranged, relief = Counter(), Counter()
    pursuit, inner, fire = Counter(), Counter(), Counter()
    guard, shots, cast_checks, targets = (Counter() for _ in range(4))
    safety_blocks, direct, move_only, waits = set(), set(), set(), set()
    elapsed, seen, dropped, open_ids, closed_ids = [], set(), {}, set(), set()
    casts, exposures, forecasts, front_days = {}, {}, set(), {}
    spacing_blocks, linked, windows, front = (Counter() for _ in range(4))
    snapshots, previews, strikes = set(), {}, []
    positions, step_changes = Counter(), Counter()
    area_blocks, redirects, trials, endings = (Counter() for _ in range(4))
    assignments, results = set(), {}
    spacing_choices = spacing_better = 0
    missing = unknown = lines_different = better = stale = truncated = 0
    required = {
        "turn_risk": ("unit", "cell", "range", "neighbors"),
        "step_risk": ("unit", "cell", "stage", "change"),
        "line": ("live_depth", "shadow_depth"), "candidate": ("compare", "range"),
        "selected": ("better",), "rank": ("stale",), "move_blocked": ("reason",),
        "observed": ("result",), "exit": ("side", "reason"),
        "cast": ("side", "tactic", "limit", "success", "complete"),
        "exposure": ("cast", "unit", "previous", "match", "found", "known", "hit", "loss",
                     "wiped", "safer", "neighbors", "nearest"),
        "guard_choice": ("choice", "cover", "legal", "blocked"),
        "relief_check": ("reason", "unit"),
        "infantry_pursuit": ("unit", "cell"),
        "burn_tick": ("ground", "unit_fire", "ship", "observed", "unit"),
        "fire_tile": ("active", "cell"),
        "defense_phase": ("from", "phase", "landed", "urgent", "assigned", "arrived",
                          "moving", "unknown", "depth", "baseline"),
        "strike_choice": ("reason", "day", "unit", "cell", "enemy"),
        "commander_step": ("unit", "changed"),
        "counter_scan": ("unit", "enemy", "late", "range", "reachable", "guard", "closed", "exposed", "legal"),
        "support_return": ("unit", "reason", "before", "planned", "cell", "anchor"),
        "split_strike": ("unit", "enemy", "day", "cell", "hits", "ready", "checked"),
        "counter_review": ("unit", "primary", "candidates", "switched", "enemy", "ship", "cell"),
        "commander_choice": ("unit", "mode", "cell"),
        "rally_plan": ("unit", "stale", "cell", "anchor", "cost"),
        "dispatch_risk": ("unit", "mode", "projected", "confirmed"),
        "post_stalled": ("unit", "cell", "gap", "days"),
        "single_range": ("caster", "tactic", "aims", "origins"),
        "raid_check": ("reason", "day", "count"),
        "special_target": ("terrain", "observed", "unit"),
        "special_watch": ("ready",),
        "fire_step": ("unit", "escape", "cell"),
        "fire_choice": ("unit", "cell", "confirmed", "projected", "outside"),
        "ship_counter": ("unit", "cell"),
        "arrival_split": ("unit", "cell", "hits", "after"),
        "ranged_step": ("cell", "stalled", "approach", "unit"),
        "ranged_wait": ("unit", "day"),
        "attack_here": ("attempted", "accepted", "enemy"),
        "cast_check": ("match", "cast", "hits"),
        "spacing_rejected": ("reason",),
        "area_check": ("blocked", "reason"),
        "area_redirect": ("result",),
        "spacing_end": ("previous", "unit", "reason"),
        "spacing_outcome": ("previous", "unit", "arrived", "spacing_result", "mission"),
    }

    for raw in lines:
        row = dict(re.findall(r"(?:^|\s)([a-z_]+)=(\S+)", raw))
        if not {"run", "seq", "battle", "decision", "event"} <= row.keys():
            missing += 1
            continue

        need = required.get(row["event"], ())
        if row["event"] in ("burn_tick", "special_target") and row.get("observed") == "1":
            need += ("loss",)
        if row["event"] == "exposure" and "position_match" in row:
            need += ("snapshot", "source", "position_known", "position_neighbors")
        if row["event"] == "cast" and row.get("complete") == "1":
            need += ("hits", "wiped", "loss")
        if row["event"] == "end" and "elapsed_us" in row:
            need += ("truncated",)
        numeric = ("seq", "decision", "dropped", "elapsed_us", "truncated", "better", "stale",
                   "limit", "hits", "wiped", "loss", "safer", "neighbors", "leaders", "gaps", "rear",
                   "exposed", "day", "previous", "found", "known", "hit", "spacing",
                   "snapshot", "position_known", "position_neighbors", "arrived", "blocked")

        if row["event"] == "defense_phase":
            numeric += ("landed", "urgent", "assigned", "moving", "unknown", "depth", "baseline", "recovery_peak",
                        "local_available", "supported")
        elif row["event"] == "counter_scan":
            numeric += required["counter_scan"]
        elif row["event"] in ("support_return", "split_strike"):
            numeric += ("unit", "anchor", "before", "checked", "enemy", "ready")
            if (not re.fullmatch(r"-1|[0-9]{1,8}", row.get("cell", "")) or
                    (row["cell"] == "-1" and "to" in row) or
                    (row["cell"] != "-1" and not re.fullmatch(r"\d+,\d+", row.get("to", "")))):
                missing += 1
                continue
        elif row["event"] == "counter_review":
            numeric += ("primary", "candidates", "switched", "enemy", "ship")
        elif row["event"] == "commander_choice":
            numeric += ("pressure_before", "pressure_after", "fragile", "assigned_target")
        elif row["event"] == "fire_choice":
            numeric += ("confirmed", "projected", "outside")
        elif row["event"] == "arrival_split":
            numeric += ("after", "extended")
        elif row["event"] == "dispatch_risk":
            numeric += ("projected", "confirmed")
        elif row["event"] == "rally_plan":
            numeric += ("cost", "anchor")

        if any(k not in row for k in need) or any(
                k in row and not re.fullmatch(
                    r"-?[0-9]{1,20}" if k == "loss" and row["event"] in ("burn_tick", "special_target")
                    else r"[0-9]{1,20}", row[k]) for k in numeric):
            missing += 1
            continue

        key = row["run"], row["seq"]
        if key in seen:
            continue
        seen.add(key)
        run = row["run"]
        dropped[run] = max(dropped.get(run, 0), int(row.get("dropped", 0)))
        event = row["event"]
        events[event] += 1
        decision = run, row["battle"], row["decision"]

        if event == "defense_phase":
            phases[row["phase"]] += 1
            if "local_available" in row:
                available = int(row["local_available"])
                covered = int(row.get("supported", "-1"))
                expected = str(covered * 100 // available if available else -1)

                if not 0 <= covered <= available or row.get("local_pct") != expected:
                    deployment["local_mismatch"] += 1
                elif available and row["phase"] in ("regroup", "last_stand"):
                    deployment["local_supported" if covered * 100 >= available * 60 else "local_below_60"] += 1

            if "recovery_peak" in row and row["phase"] in ("regroup", "last_stand"):
                peak = int(row["recovery_peak"])
                arrived = int(row["arrived"])
                expected = str(arrived * 100 // peak if peak else -1)

                if arrived > peak or row.get("recovery_pct") != expected:
                    deployment["recovery_mismatch"] += 1
                elif not peak:
                    deployment["awaiting_arrival"] += 1
                elif arrived * 100 < peak * 60:
                    deployment["below_60_pct"] += 1

            if row["phase"] != row["from"]:
                transitions[row["from"] + "_to_" + row["phase"]] += 1
            if row["landed"] == "1":
                landing_decisions.add(decision)
                landed["urgent" if row["urgent"] == "1" else "outside_core"] += 1

            if int(row["assigned"]) != sum(int(row[k]) for k in ("arrived", "moving", "unknown")):
                deployment["power_mismatch"] += 1
            if row["depth"] != row["baseline"]:
                deployment["depth_changed"] += 1
            if int(row["assigned"]) and not int(row["arrived"]):
                deployment["none_arrived"] += 1
        elif decision in landing_decisions:
            if event == "relief_check":
                landed["relief_" + row["reason"]] += 1
            elif event == "strike_choice":
                landed["strike_" + row["reason"]] += 1
            elif event == "move_blocked" and row["reason"] in ("defense_core", "tactic_hold"):
                landed["blocked_" + row["reason"]] += 1

        # A selected move and a completed hit are distinct. Credit only
        # a confirmed original target, firing position and same-day actor.
        if event == "rally_plan":
            if row.get("to"):
                rallies[decision] = row["to"]
                deployment["rally_candidate"] += 1
                if row["anchor"] != "0":
                    deployment["rally_with_ally"] += 1
            else:
                deployment["rally_no_cell"] += 1
        elif event == "move_result" and decision in rallies:
            dest = rallies.pop(decision)
            outcome = "rejected" if row.get("accepted") != "1" else (
                "accepted" if row.get("cell") == dest else "redirected")
            deployment["rally_" + outcome] += 1
        elif event == "end" and decision in rallies:
            rallies.pop(decision)
            deployment["rally_not_sent"] += 1
        elif event == "dispatch_risk" and int(row["projected"]) > int(row["confirmed"]):
            deployment["tentative_filtered_" + row["mode"]] += 1

        if event == "arrival_split" and row.get("delayed") == "1":
            if row.get("extended") == "1":
                deployment["delayed_extended"] += 1
            deployment["delayed_no_cell" if row["cell"] == "-1" else "delayed_candidate"] += 1
            if row.get("to"):
                followups[decision] = ("delayed", row["to"])
        elif event == "commander_choice":
            commander_steps[row["mode"]] += 1
            if row.get("fragile") == "1":
                commander_steps["fragile"] += 1
                if row.get("assigned_target") == "0":
                    commander_steps["without_target"] += 1
                if int(row.get("pressure_after", 0)) < int(row.get("pressure_before", 0)):
                    commander_steps["lower_pressure"] += 1

            if row.get("to"):
                followups[decision] = ("commander_" + row["mode"], row["to"])
        elif event == "post_stalled":
            deployment["stalled_released"] += 1
        elif event == "move_result" and decision in followups:
            kind, dest = followups.pop(decision)
            bucket = deployment if kind == "delayed" else commander_steps
            outcome = "rejected" if row.get("accepted") != "1" else (
                "accepted" if row.get("cell") == dest else "redirected")
            bucket[kind + "_" + outcome] += 1
        elif event == "end" and decision in followups:
            kind, _ = followups.pop(decision)
            bucket = deployment if kind == "delayed" else commander_steps
            bucket[kind + "_not_sent"] += 1

        if event == "support_return":
            if "to" in row:
                returns[decision] = row["to"]
                deployment["return_supported" if row["anchor"] != "0" else "return_partial"] += 1
            else:
                deployment["return_no_cell"] += 1
        elif event == "move_result" and decision in returns:
            dest = returns.pop(decision)
            outcome = "rejected" if row.get("accepted") != "1" else (
                "accepted" if row.get("cell") == dest else "redirected")
            deployment["return_" + outcome] += 1
        elif event == "end" and decision in returns:
            returns.pop(decision)
            deployment["return_not_sent"] += 1

        if event == "counter_scan":
            if (row["late"] not in ("0", "1") or
                    sum(int(row[k]) for k in ("guard", "closed", "exposed", "legal")) != int(row["reachable"])):
                missing += 1
                continue

            strike_choices["scanned_targets"] += 1
            if row["late"] == "1":
                strike_choices["late_legal" if int(row["legal"]) else "late_blocked"] += 1
            for field in ("guard", "closed", "exposed", "legal"):
                strike_choices["cells_" + field] += int(row[field])
        elif event == "counter_review":
            strike_choices["counter_reviewed"] += 1
            if row["switched"] == "1":
                strike_choices["ship_switched" if row["ship"] == "1" else "infantry_switched"] += 1

        if event == "commander_step":
            commander_steps["redirected" if row["changed"] == "1" else "kept"] += 1
        elif event == "split_strike":
            if "to" in row:
                chosen[decision] = dict(row, cell=row["to"], reason="split")
                strike_choices["split_chosen"] += 1
            else:
                strike_choices["split_no_cell"] += 1
        elif event == "strike_choice":
            chosen[decision] = row
            strike_choices[row["reason"] + "_chosen"] += 1
        elif event == "move_result" and decision in chosen:
            pick = chosen.pop(decision)
            if row.get("accepted") == "1" and row.get("cell") == pick["cell"]:
                strike_choices[pick["reason"] + "_accepted"] += 1
                accepted[decision[:2]] = pick
            elif pick["reason"] == "split":
                strike_choices["split_redirected" if row.get("accepted") == "1" else "split_rejected"] += 1
        elif event == "begin" and decision[:2] in accepted:
            pick = accepted[decision[:2]]
            if (row.get("day"), row.get("actor"), row.get("pos")) != (pick["day"], pick["unit"], pick["cell"]):
                accepted.pop(decision[:2])
        elif event == "cast" and decision[:2] in accepted:
            pick = accepted[decision[:2]]
            if row.get("caster") == pick["unit"] and row.get("side") == "1":
                accepted.pop(decision[:2])
                origin = re.search(r" 위치 (\d+,\d+) ", raw)
                cast_targets = re.findall(r" / (\d+)\(편 0\)", raw)

                if (row["success"] == row["complete"] == "1" and origin and
                        origin[1] == pick["cell"] and pick["enemy"] in cast_targets):
                    strike_choices[pick["reason"] + "_cast"] += 1
        elif event == "normal_attack" and decision[:2] in accepted:
            pick = accepted[decision[:2]]
            if row.get("unit") == pick["unit"] and row.get("committed") == "1":
                accepted.pop(decision[:2])
                if (row.get("enemy"), row.get("pos"), row.get("success")) == (pick["enemy"], pick["cell"], "1"):
                    strike_choices[pick["reason"] + "_attack"] += 1
                    if row.get("observed") == "1" and "loss" in row:
                        strike_choices[pick["reason"] + "_loss"] += int(row["loss"])

        if event == "guard_choice":
            guard["evaluated"] += 1
            guard["cover_recommended"] += row["cover"] != "0"
            guard["after_leash"] += row["blocked"] == "1"
            guard["no_legal_cell"] += row["legal"] == "0"
        elif event == "cast_check":
            bucket = ("previous_day_" if row.get("age") == "1" else "") + row["match"]
            cast_checks[bucket] += 1
            if int(row["hits"]) >= 2:
                cast_checks["multi_" + bucket] += 1
        elif event == "relief_check":
            relief[row["reason"]] += 1
            if row.get("inner") == "1":
                inner[row["reason"]] += 1
        elif event == "fire_tile":
            fire["lit_seen" if row["active"] == "1" else "clear_seen"] += 1
        elif event == "burn_tick":
            kind = ("ship" if row["ship"] == "1" else
                    "both" if row["ground"] == row["unit_fire"] == "1" else
                    "ground" if row["ground"] == "1" else
                    "status" if row["unit_fire"] == "1" else "unknown")
            burns[kind + "_ticks"] += 1
            if row["observed"] == "1":
                burns[kind + "_loss"] += max(0, int(row["loss"]))
            else:
                burns["unobserved"] += 1
        elif event == "raid_check":
            raids["check_" + row["reason"]] += 1
        elif event == "raid" and "unit" in row and "day" in row:
            members = raid_days[run, row["battle"], row["day"]]
            members.add(row["unit"])
            raids["max_daily_units"] = max(raids["max_daily_units"], len(members))
        elif event == "special_watch":
            special["ready_checks" if row["ready"] == "1" else "other_checks"] += 1
        elif event == "special_target":
            key = "terrain_" + row["terrain"]
            if row["observed"] != "1":
                special["unobserved"] += 1
            else:
                special[key + ("_hit" if int(row["loss"]) > 0 else "_no_loss")] += 1
        elif event == "fire_choice":
            fire["shared" if int(row["confirmed"]) >= 2 else "clear_of_pairs"] += 1
            if row["outside"] == "1":
                fire["outside_core"] += 1
        elif event == "arrival_split" and row.get("delayed") != "1":
            deployment["arrival_no_cell" if row["cell"] == "-1" else "arrival_candidate"] += 1
        elif event == "ship_counter":
            deployment["ship_no_cell" if row["cell"] == "-1" else "ship_candidate"] += 1
        elif event == "fire_step":
            kind = "evacuation" if row["escape"] == "1" else "redirect"
            fire[kind + ("_no_cell" if row["cell"] == "-1" else "_candidate")] += 1
        elif event == "infantry_pursuit":
            pursuit["no_cell" if row["cell"] == "-1" else
                    "flank_candidate" if row.get("flank") == "1" else
                    "approach_candidate" if row.get("approach") == "1" else "strike_candidate"] += 1
            if row.get("repeat") == "1":
                pursuit["repeated_block"] += 1
        elif event == "ranged_step":
            ranged["no_cell" if row["cell"] == "-1" else
                   "approach_candidate" if row["approach"] == "1" else "firing_candidate"] += 1
            if row["stalled"] == "1":
                ranged["after_stall"] += 1
        elif event == "ranged_wait":
            ranged["wait"] += 1
        elif event == "attack_here":
            shots["accepted" if row["accepted"] == "1" else
                  "rejected" if row["attempted"] == "1" else "no_request"] += 1
        elif event == "rank":
            kind = ("direct" if row.get("direct") == "1" else
                    "move_only" if row.get("direct") == "0" and row.get("after_move") == "1" else "unknown")
            targets[kind] += 1
            if kind == "direct":
                direct.add(decision)
            if kind == "move_only":
                move_only.add(decision)
        elif event == "move_blocked" and row["reason"] in {
                "tactic_hold", "guard_leash", "guard_exposure", "area_hold", "area_no_step",
                "defense_core", "commander_hold", "no_regroup_step"}:
            safety_blocks.add(decision)
        elif event == "action" and row.get("action") == "6":
            waits.add(decision)

        if event == "begin":
            open_ids.add(decision)
        elif event == "turn_risk":
            snapshots.add((*decision, row["unit"], row["cell"]))
        elif event == "step_risk":
            cell = (*decision, row["unit"], row["cell"])
            step_changes[row["stage"] + "_" + row["change"]] += 1
            if row["stage"] == "preview":
                previews[cell] = min(int(row["seq"]), previews.get(cell, int(row["seq"])))
            elif row["stage"] == "strike":
                strikes.append((cell, int(row["seq"])))
        elif event == "end" and "elapsed_us" in row:
            closed_ids.add(decision)
            elapsed.append(int(row["elapsed_us"]))
            truncated += int(row["truncated"])
        elif event == "line":
            lines_different += row["live_depth"] != row["shadow_depth"]
            if {"day", "guard", "leaders", "gaps", "rear", "exposed"} <= row.keys():
                # Multiple actors observe the same guard. Keep its last valid observation per day.
                slot = (run, row["battle"], row["guard"], row["day"])
                if int(row["leaders"]) + int(row["rear"]) and (
                        slot not in front_days or int(row["seq"]) > int(front_days[slot]["seq"])):
                    front_days[slot] = row
        elif event == "candidate":
            alternatives[row["compare"]] += 1
            unknown += row["range"] == "-1"
            spacing_choices += int(row.get("spacing", 0))
        elif event == "spacing_rejected":
            spacing_blocks[row["reason"]] += 1
        elif event == "area_check" and row["blocked"] == "1":
            area_blocks[row["reason"]] += 1
        elif event == "area_redirect":
            redirects[row["result"]] += 1
        elif event == "spacing_applied" and "unit" in row:
            assignments.add((*decision, row["unit"]))
        elif event == "spacing_outcome":
            key = (run, row["battle"], row["previous"], row["unit"])
            if key not in results or int(row["seq"]) > int(results[key]["seq"]):
                results[key] = row
        elif event == "spacing_end":
            endings[row["reason"]] += 1
        elif event == "selected":
            better += int(row["better"]) > 0
            spacing_better += int(row.get("safer", 0)) > 0
            forecasts.add(decision)
        elif event == "exposure":
            exposures[(run, row["battle"], row["cast"], row["unit"])] = row
        elif event == "rank":
            stale += int(row["stale"])
        elif event == "move_blocked":
            blocked[row["reason"]] += 1
        elif event == "observed":
            outcomes[row["result"]] += 1
        elif event == "exit" and row["side"] == "1":
            reasons[row["reason"]] += 1
        elif event == "cast" and row["side"] == "0":
            if "cast" in row:
                casts[(run, row["battle"], row["cast"])] = row
            t = tactics[row["tactic"]]
            t["log_limit"] += int(row["limit"])

            if row["success"] != "1" or row["complete"] != "1":
                t["failed_or_incomplete"] += 1
                continue

            hits, wiped = int(row["hits"]), int(row["wiped"])
            t["casts"] += 1
            t["hits_" + (str(hits) if hits < 3 else "3plus")] += 1
            t["multi_wipe_casts"] += wiped >= 2
            t["wiped_units"] += wiped
            t["lost_soldiers"] += int(row["loss"])

    # Joining after parsing also supports reversed order of the rotated logs.
    for (run, battle, cast, unit), row in exposures.items():
        action = casts.get((run, battle, cast))
        if not action or action["complete"] != "1" or action["success"] != "1" or row["found"] != "1":
            linked["incomplete"] += 1
            continue

        # Independent of whether the original post was feasible or ever reached.
        if "position_match" in row and row["hit"] == "1":
            status = row["position_match"]
            if status == "matched":
                snap = (run, battle, row["snapshot"], unit, row.get("actual"))
                if row["source"] == "observed" and snap not in snapshots:
                    status = "missing_snapshot"
                elif row["source"] == "accepted" and snap[:3] not in open_ids:
                    status = "missing_decision"
                else:
                    status = row["source"]

            positions[status + "_hits"] += 1
            positions[status + "_wiped"] += int(row["wiped"])

        if row["match"] != "matched":
            linked[row["match"]] += 1
            continue

        if (run, battle, row["previous"]) not in forecasts:
            linked["missing_selection"] += 1
            continue

        linked["matched"] += 1
        group = "unknown" if row["known"] == "0" else (
            "same_caster" if row["nearest"] == action.get("caster") else "other_caster")
        key = group + ("_clustered" if int(row["neighbors"]) else "_alone")
        windows[key + "_observations"] += 1

        if row["hit"] == "1":
            windows[key + "_hits"] += 1
            windows[key + "_wiped"] += int(row["wiped"])
            windows[key + "_multi_hits"] += int(action["hits"]) >= 2
            windows[key + "_with_safer_option"] += int(row["safer"]) > 0

    for row in front_days.values():
        front["guard_days"] += 1
        front["with_unfilled_leader_post"] += int(row["gaps"]) > 0
        front["with_unprotected_rear"] += int(row["exposed"]) > 0

    for key in assignments:
        row = results.get(key)
        if not row:
            trials["no_observation"] += 1
            continue

        trials["observed"] += 1
        trials["arrived"] += row["arrived"] == "1"
        trials["safer"] += row["spacing_result"] == "safer"
        trials["mission"] += row["mission"] == "1"
        trials["safer_and_mission"] += row["spacing_result"] == "safer" and row["mission"] == "1"

    elapsed.sort()

    def percentile(q):
        return elapsed[ceil(len(elapsed) * q) - 1] if elapsed else None

    idle = safety_blocks & waits & closed_ids
    return dict(events=events, comparisons=alternatives, selected_with_alternative=better,
                ranged_choices=ranged, relief_checks=relief,
                infantry_choices=pursuit, inner_relief_checks=inner, fire_choices=fire,
                defense_phases=phases, phase_transitions=transitions,
                landing_decisions=landed, defense_checks=deployment,
                strike_choices=strike_choices, commander_steps=commander_steps,
                burn_resolution=burns, raid_decisions=raids, special_targets=special,
                guard_choices=guard, attack_requests=shots, ranked_targets=targets, cast_checks=cast_checks,
                blocked_waits=dict(total=len(idle), direct=len(idle & direct),
                                   move_only=len((idle & move_only) - direct), unknown=len(idle - direct - move_only)),
                step_risks=step_changes, strikes_previewed=sum(previews.get(key, seq) < seq for key, seq in strikes),
                position_links=positions,
                area_blocks=area_blocks, redirect_choices=redirects,
                spacing_outcomes=trials, spacing_endings=endings,
                spacing_candidates=spacing_choices, decisions_with_safer_spacing=spacing_better,
                spacing_exclusions=spacing_blocks, exposure_links=linked,
                observed_unit_casts=windows, frontier=front,
                unknown_risk_candidates=unknown, different_line_depths=lines_different,
                stale_chase_evaluations=stale, movement_blocks=blocked, observations=outcomes,
                defender_exits=reasons, unknown_exit_ratio=(reasons["unknown"] / sum(reasons.values())
                                                           if reasons else None),
                attacker_tactics=dict(tactics), elapsed_us_p50=percentile(.5), elapsed_us_p95=percentile(.95),
                malformed=missing, truncated=truncated, dropped=sum(dropped.values()),
                unfinished_decisions=len(open_ids - closed_ids))


def read_logs(paths):
    for path in paths:
        with path.open(encoding="utf-8-sig") as file:
            yield from file


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("logs", nargs="+", type=Path)
    print(json.dumps(summarize(read_logs(parser.parse_args().logs)), indent=2, ensure_ascii=False))
