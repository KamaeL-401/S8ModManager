import unittest

from summarize_battle_compare import summarize


def event(seq, text, battle=1, decision=4):
    return f"run=1-a seq={seq} battle={battle} decision={decision} dropped=0 event={text}"


class CompareLogTest(unittest.TestCase):
    def test_late_targets_and_return(self):
        scan = "counter_scan unit=8 enemy=2 late=1 range=1 reachable=4 guard=1 closed=1 exposed=1 legal=1"
        step = "support_return unit=8 reason=core before=7 planned=-1 cell=55 anchor=12 to=5,5"
        rows = [event(1, scan), event(2, step), event(3, "move_result accepted=1 cell=5,5"),
                event(4, step, decision=6), event(5, "move_result accepted=1 cell=5,4", decision=6),
                event(6, step, decision=7), event(7, "move_result accepted=0 cell=5,5", decision=7)]
        result = summarize(rows + rows)
        self.assertEqual(result["strike_choices"], dict(scanned_targets=1, late_legal=1, cells_closed=1,
                                                       cells_legal=1, cells_guard=1, cells_exposed=1))
        self.assertEqual(result["defense_checks"], dict(return_supported=3, return_accepted=1,
                                                       return_redirected=1, return_rejected=1))
        self.assertEqual(summarize([event(1, scan.replace("reachable=4", "reachable=3")),
                                    event(2, step.split(" to=")[0])])["malformed"], 2)

    def test_split_shot_outcomes(self):
        pick = "split_strike day=5 unit=15 enemy=5 cell=52 hits=2 ready=0 checked=3 to=5,2"
        rows = [event(1, pick), event(2, "move_result accepted=1 cell=5,2"),
                event(3, "begin day=5 actor=15 pos=5,2", decision=5)]
        cast = "cast caster=15 side=1 tactic=3 success=1 hits=1 wiped=0 loss=400 complete=1 limit=0 위치 5,2 aim=5,4 / 5(편 0)"
        post_cast = [event(4, cast, decision=0),
                     event(5, "rank enemy=2 direct=0 after_move=1 stale=0", decision=6)]
        self.assertEqual(summarize(rows + post_cast)["ranked_targets"]["move_only"], 1)
        hit = "normal_attack unit=15 enemy=5 pos=5,2 committed=1 success=1 observed=1 loss=323"
        self.assertEqual(summarize(rows + [event(4, cast, decision=0)])["strike_choices"],
                         dict(split_chosen=1, split_accepted=1, split_cast=1))
        self.assertEqual(summarize(rows + [event(4, hit)])["strike_choices"],
                         dict(split_chosen=1, split_accepted=1, split_attack=1, split_loss=323))
        for wrong in [cast.replace(" / 5", " / 1"), cast.replace("위치 5,2", "위치 5,3")]:
            self.assertNotIn("split_cast", summarize(rows + [event(4, wrong)])["strike_choices"])
        self.assertEqual(summarize([rows[0], event(2, "move_result accepted=0 cell=5,2"),
                                    event(4, hit)])["strike_choices"], dict(split_chosen=1, split_rejected=1))

    def test_all_blocked_waits(self):
        for reason in ("defense_core", "commander_hold", "no_regroup_step"):
            result = summarize([event(1, "move_blocked reason=" + reason), event(2, "action action=6"),
                                event(3, "end elapsed_us=12 truncated=0")])
            self.assertEqual(result["blocked_waits"]["unknown"], 1)

    def test_remaining_defenders_and_counter(self):
        rows = [
            event(1, "defense_phase from=last_stand phase=last_stand landed=0 urgent=1 assigned=100 "
                     "arrived=20 moving=0 unknown=80 depth=2 baseline=2 local_available=80 supported=48 local_pct=60"),
            event(2, "commander_choice mode=withdraw unit=7 cell=14 to=1,4 fragile=1 assigned_target=0 "
                     "pressure_before=3 pressure_after=0"),
            event(3, "move_result accepted=1 cell=1,4"),
            event(4, "counter_review unit=11 primary=6 candidates=1 switched=1 enemy=3 ship=1 cell=55", decision=44),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["defense_checks"], {"local_supported": 1})
        self.assertEqual(report["commander_steps"], dict(fragile=1, without_target=1, lower_pressure=1,
                                                         withdraw=1, commander_withdraw_accepted=1))
        self.assertEqual(report["strike_choices"], dict(counter_reviewed=1, ship_switched=1))
        self.assertEqual(summarize([rows[0].replace("supported=48", "supported=99")])["defense_checks"],
                         {"local_mismatch": 1})

    def test_rally_and_dispatch(self):
        rows = [
            event(1, "rally_plan unit=11 stale=1 cell=55 anchor=12 cost=38 to=5,5"),
            event(2, "move_result accepted=1 cell=5,5"),
            event(3, "dispatch_risk unit=7 mode=withdraw projected=5 confirmed=0", decision=5),
            event(4, "rally_plan unit=9 stale=1 cell=-1 anchor=0 cost=0", decision=6),
            event(5, "arrival_split unit=11 delayed=1 extended=1 cell=12 hits=3 after=0 to=1,2", decision=7),
            event(6, "move_result accepted=0 cell=1,2", decision=7),
        ]
        self.assertEqual(summarize(rows + rows)["defense_checks"], dict(
            rally_candidate=1, rally_with_ally=1, rally_accepted=1, rally_no_cell=1,
            tentative_filtered_withdraw=1, delayed_extended=1, delayed_candidate=1, delayed_rejected=1))

    def test_next_day_and_commander(self):
        rows = [
            event(1, "arrival_split unit=14 delayed=1 cell=55 hits=3 after=0 to=5,5"),
            event(2, "move_result accepted=1 cell=5,5"),
            event(3, "post_stalled unit=13 cell=65 gap=3 days=2"),
            event(4, "commander_choice mode=withdraw unit=7 cell=14 to=1,4", decision=55),
            event(5, "move_result accepted=1 cell=1,3", decision=55),
            event(6, "arrival_split unit=11 delayed=1 cell=-1 hits=2 after=2", decision=57),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["defense_checks"], dict(delayed_candidate=1, delayed_accepted=1,
                                                       stalled_released=1, delayed_no_cell=1))
        self.assertEqual(report["commander_steps"], dict(withdraw=1, commander_withdraw_redirected=1))

    def test_recovery_and_fire(self):
        rows = [
            event(1, "defense_phase from=regroup phase=last_stand landed=1 urgent=1 assigned=85306 "
                     "arrived=1640 moving=0 unknown=83666 depth=2 baseline=2 recovery_peak=62906 recovery_pct=2"),
            event(2, "fire_choice unit=13 cell=489 confirmed=2 projected=0 outside=1"),
            event(3, "arrival_split unit=14 cell=55 hits=3 after=0"),
            event(4, "ship_counter unit=11 cell=-1"),
            event(5, "defense_phase from=regroup phase=regroup landed=0 urgent=0 assigned=40 "
                     "arrived=40 moving=0 unknown=0 depth=2 baseline=2 recovery_peak=80 recovery_pct=20"),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["defense_checks"], dict(below_60_pct=1, arrival_candidate=1,
                                                       ship_no_cell=1, recovery_mismatch=1))
        self.assertEqual(report["fire_choices"], dict(shared=1, outside_core=1))

    def test_defense_phase_and_landing(self):
        rows = [
            event(1, "defense_phase from=hold phase=regroup landed=1 urgent=0 assigned=64954 "
                     "arrived=14416 moving=0 unknown=50538 depth=6 baseline=0"),
            event(2, "relief_check reason=inner_assigned unit=12"),
            event(3, "strike_choice reason=projected_only day=9 unit=9 cell=19,15 enemy=1"),
            event(4, "defense_phase from=regroup phase=last_stand landed=0 urgent=1 assigned=100 "
                     "arrived=0 moving=100 unknown=0 depth=2 baseline=2", decision=5),
            event(5, "move_blocked reason=defense_core", decision=5),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["defense_phases"], dict(regroup=1, last_stand=1))
        self.assertEqual(report["phase_transitions"], dict(hold_to_regroup=1, regroup_to_last_stand=1))
        self.assertEqual(report["landing_decisions"],
                         dict(outside_core=1, relief_inner_assigned=1, strike_projected_only=1))
        self.assertEqual(report["defense_checks"], dict(depth_changed=1, none_arrived=1))


    def test_verified_attack_after_move(self):
        rows = [
            event(1, "strike_choice reason=equal day=2 unit=15 cell=3,5 enemy=1"),
            event(2, "move_result cell=3,5 accepted=1 strike=1"),
            event(3, "begin day=2 actor=15 pos=3,5", decision=5),
            event(4, "normal_attack unit=15 enemy=1 pos=3,5 committed=1 success=1 observed=1 loss=262", decision=0),
            event(5, "strike_choice reason=ranged_pair day=3 unit=13 cell=4,4 enemy=2", decision=27),
            event(6, "move_result cell=4,4 accepted=1 strike=1", decision=27),
            event(7, "begin day=4 actor=13 pos=4,4", decision=28),
            event(8, "normal_attack unit=13 enemy=2 pos=4,4 committed=1 success=1 observed=1 loss=499", decision=0),
            event(9, "commander_step unit=11 changed=1"),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["strike_choices"], dict(equal_chosen=1, equal_accepted=1, equal_attack=1,
                         equal_loss=262, ranged_pair_chosen=1, ranged_pair_accepted=1))
        self.assertEqual(report["commander_steps"], dict(redirected=1))


    def test_resolution_and_raid_roster(self):
        rows = [
            event(1, "burn_tick unit=12 ground=1 unit_fire=0 ship=0 observed=1 loss=100"),
            event(2, "burn_tick unit=16 ground=0 unit_fire=1 ship=1 observed=1 loss=200"),
            event(3, "burn_tick unit=13 ground=1 unit_fire=1 ship=0 observed=0"),
            event(4, "fire_tile active=1 cell=3,3"),
            event(5, "raid day=3 unit=12"), event(6, "raid day=3 unit=12"),
            event(7, "raid day=3 unit=13"), event(8, "raid day=4 unit=15"),
            event(9, "special_target terrain=11 unit=16 observed=1 loss=300"),
            event(10, "special_target terrain=11 unit=17 observed=1 loss=0"),
        ]
        r = summarize(rows + rows)
        self.assertEqual(r["burn_resolution"], dict(ground_ticks=1, ground_loss=100,
                         ship_ticks=1, ship_loss=200, both_ticks=1, unobserved=1))
        self.assertEqual(r["fire_choices"], dict(lit_seen=1))
        self.assertEqual(r["raid_decisions"]["max_daily_units"], 2)
        self.assertEqual(r["special_targets"], dict(terrain_11_hit=1, terrain_11_no_loss=1))


    def test_terrain_fire_does_not_count_as_damage_or_movement(self):
        rows = [
            event(1, "fire_step unit=12 escape=1 cell=31"),
            event(2, "fire_step unit=14 escape=0 cell=-1"),
            event(3, "move_blocked reason=terrain_fire"),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["fire_choices"], dict(evacuation_candidate=1, redirect_no_cell=1))
        self.assertEqual(report["movement_blocks"]["terrain_fire"], 1)
        self.assertFalse(report["attacker_tactics"])
        self.assertFalse(report["observations"])

    def test_inner_support_and_infantry_candidates(self):
        rows = [
            event(1, "infantry_pursuit unit=14 cell=62"),
            event(2, "infantry_pursuit unit=15 cell=-1"),
            event(3, "infantry_pursuit unit=15 cell=31 approach=1 flank=0 repeat=0"),
            event(4, "infantry_pursuit unit=15 cell=30 approach=1 flank=1 repeat=1"),
            event(5, "relief_check unit=15 reason=inner_assigned inner=1"),
            event(6, "relief_check unit=14 reason=reserve inner=0"),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["inner_relief_checks"], {"inner_assigned": 1})
        self.assertEqual(report["infantry_choices"], dict(no_cell=1, strike_candidate=1,
                                                         approach_candidate=1, flank_candidate=1, repeated_block=1))
        self.assertFalse(report["attack_requests"])

    def test_ranged_candidate_does_not_count_as_attack(self):
        rows = [
            event(1, "relief_check unit=16 reason=inner_line cell=-1"),
            event(2, "ranged_step unit=16 cell=-1 stalled=0 approach=0"),
            event(3, "ranged_wait unit=16 day=2"),
            event(4, "ranged_step unit=16 cell=21 stalled=1 approach=1", decision=5),
            event(5, "ranged_step unit=16 cell=31 stalled=0 approach=0", decision=6),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["ranged_choices"], dict(no_cell=1, wait=1, after_stall=1,
                                                       approach_candidate=1, firing_candidate=1))
        self.assertEqual(report["relief_checks"], {"inner_line": 1})
        self.assertFalse(report["attack_requests"])
        self.assertEqual(report["malformed"], 0)

    def test_previous_day_not_counted_as_live(self):
        report = summarize([event(1, "cast_check match=exact cast=1 hits=2 age=1"),
                            event(2, "cast_check match=exact cast=2 hits=1 age=0")])
        self.assertEqual(report["cast_checks"]["exact"], 1)
        self.assertEqual(report["cast_checks"]["multi_previous_day_exact"], 1)

    def test_guard_and_direct_attacks(self):
        rows = [
            event(1, "guard_choice choice=57 cover=12 legal=2 blocked=1"),
            event(2, "rank enemy=2 direct=0 after_move=1 stale=0"),
            event(3, "move_blocked reason=tactic_hold"),
            event(4, "action action=6"),
            event(5, "end elapsed_us=12 truncated=0"),
            event(6, "cast_check match=origin_missing cast=5 hits=3"),
            event(7, "rank enemy=5 direct=1 after_move=1 stale=0", decision=5),
            event(8, "attack_here attempted=1 accepted=1 enemy=5", decision=5),
            event(9, "action action=2", decision=5),
            event(10, "end elapsed_us=12 truncated=0", decision=5),
        ]
        report = summarize(rows + rows)
        self.assertEqual(report["guard_choices"]["cover_recommended"], 1)
        self.assertEqual(report["attack_requests"]["accepted"], 1)
        self.assertEqual(report["blocked_waits"], dict(total=1, direct=0, move_only=1, unknown=0))
        self.assertEqual(report["cast_checks"]["multi_origin_missing"], 1)

    def test_separate_diversion_and_verified_outcomes(self):
        rows = [
            event(1, "spacing_applied unit=11 from=4,4 to=4,5"),
            event(2, "area_check blocked=1 reason=projected"),
            event(3, "area_redirect result=post"),
            event(4, "spacing_outcome previous=4 unit=11 arrived=0 spacing_result=safer mission=0", decision=5),
            event(5, "spacing_outcome previous=4 unit=11 arrived=1 spacing_result=safer mission=1", decision=6),
            event(6, "spacing_end previous=4 unit=11 reason=arrived", decision=6),
            event(7, "spacing_applied unit=11 from=4,4 to=4,5", battle=2),
            event(8, "spacing_end previous=4 unit=11 reason=native_rejected", battle=2),
        ]
        result = summarize(list(reversed(rows)) + rows)
        self.assertEqual(result["area_blocks"], {"projected": 1})
        self.assertEqual(result["redirect_choices"], {"post": 1})
        self.assertEqual(result["spacing_outcomes"]["no_observation"], 1)
        self.assertEqual(result["spacing_outcomes"]["safer_and_mission"], 1)
        self.assertEqual(result["spacing_endings"]["native_rejected"], 1)
        self.assertEqual(summarize(rows[:4])["spacing_outcomes"]["mission"], 0)

    def test_early_warning_and_actual_position_are_independent_of_post(self):
        rows = [
            event(1, "begin actor=13"),
            event(2, "turn_risk unit=14 cell=4,3 range=1 neighbors=1"),
            event(3, "step_risk unit=13 cell=2,4 stage=preview change=higher"),
            event(4, "step_risk unit=13 cell=2,4 stage=strike change=higher"),
            event(5, "step_risk unit=13 cell=2,4 stage=strike change=unknown", battle=2),
            event(6, "exposure cast=11 unit=14 previous=0 match=no_decision known=0 found=1 hit=1 "
                     "neighbors=0 nearest=0 loss=5958 wiped=1 safer=0 actual=4,3 snapshot=4 "
                     "position_match=matched source=observed position_known=1 position_neighbors=1", decision=0),
            event(7, "cast cast=11 side=0 caster=1 tactic=7 complete=1 limit=0 success=1 "
                     "hits=3 wiped=3 loss=24950", decision=0),
        ]
        result = summarize(list(reversed(rows)) + rows)
        self.assertEqual(result["strikes_previewed"], 1)
        self.assertEqual(result["step_risks"]["strike_higher"], 1)
        self.assertEqual(result["position_links"]["observed_wiped"], 1)
        self.assertEqual(result["exposure_links"], {"no_decision": 1})
        self.assertEqual(summarize(rows[2:])["position_links"]["missing_snapshot_hits"], 1)

    def test_actual_positions_and_rotation(self):
        rows = [
            event(1, "begin actor=6"),
            event(2, "selected better=2 safer=1"),
            event(3, "end elapsed_us=100 truncated=0"),
            event(4, "exposure cast=7 unit=6 previous=4 match=matched known=1 found=1 hit=1 "
                     "neighbors=2 nearest=1 loss=9000 wiped=1 safer=1", decision=0),
            event(5, "exposure cast=7 unit=7 previous=9 match=different_position known=1 found=1 hit=1 "
                     "neighbors=1 nearest=1 loss=5000 wiped=1 safer=0", decision=0),
            event(6, "cast cast=7 side=0 caster=1 tactic=10 complete=1 limit=0 success=1 "
                     "hits=2 wiped=2 loss=14000", decision=0),
            event(7, "exit side=1 reason=tactic unit=6 cast=7", decision=0),
        ]
        result = summarize(list(reversed(rows)) + rows)
        self.assertEqual(result["attacker_tactics"]["10"]["wiped_units"], 2)
        self.assertEqual(result["exposure_links"], {"matched": 1, "different_position": 1})
        self.assertEqual(result["observed_unit_casts"]["same_caster_clustered_multi_hits"], 1)
        self.assertEqual(result["unfinished_decisions"], 0)
        self.assertEqual(result["decisions_with_safer_spacing"], 1)

    def test_no_cross_battle_or_incomplete_links(self):
        victim = ("exposure cast=7 unit=6 previous=4 match=matched known=0 found=1 hit=1 "
                  "neighbors=1 nearest=0 loss=9000 wiped=1 safer=0")
        result = summarize([
            event(1, "selected better=0"),
            event(2, victim),
            event(3, "cast cast=7 side=0 caster=1 tactic=10 complete=0 limit=0 success=1"),
            event(4, victim, battle=2),
            event(5, "cast cast=7 side=0 caster=1 tactic=10 complete=1 limit=0 success=1 "
                     "hits=2 wiped=2 loss=14000", battle=2),
            event(6, "candidate range=3 compare=better neighbors=bad"),
        ])
        self.assertEqual(result["exposure_links"], {"incomplete": 1, "missing_selection": 1})
        self.assertFalse(result["observed_unit_casts"])
        self.assertEqual(result["malformed"], 1)

    def test_last_valid_guard_observation_per_day(self):
        line = "line live_depth=0 shadow_depth=0 leaders=1 rear=1 guard=2,4"
        rows = [event(1, line + " day=1 gaps=1 exposed=1"),
                event(2, line + " day=1 gaps=0 exposed=0"),
                event(3, line + " day=2 gaps=1 exposed=1")]
        result = summarize(reversed(rows))
        self.assertEqual(result["frontier"], {"guard_days": 2, "with_unfilled_leader_post": 1,
                                              "with_unprotected_rear": 1})


if __name__ == "__main__":
    unittest.main()
