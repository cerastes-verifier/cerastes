# Audit CL (Opus): the lint's copy form, and the re-read of Audit C's C1 (M4.5e1f session 1)

Audited: `refs/tmp/e1f-s1-p2` = b6661465b3 against Commit 2's lint (W/scripts) and against `refs/tmp/e1f-s1-p1`. 2026-12-26, 23:35 to 23:55 New York. No prover ran. S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1`; my scripts and logs are in `S/auditor-cl/`. Line numbers are p2's.

## Verdict

**Clean. Nothing blocks Commit 3, nothing SHOULD-FIX.** The lint takes no new text with an `inhale` other than item 5's statement before a pinned `copy_arr_<t>` call; nothing is loosened for a call's statement; the view is the base text. `many_field_atoms` can only switch a copy's statement off, calls are untouched, and every kind of atom in C1's table is counted. Four notes, the first with one open measurement.

## 1. The lint's copy form

**No new text but item 5's (read, then tried).**
- By reading (`scripts/lint_viper.py`): with no copy statement in the file every changed line does what Commit 2's did (the copy branch at 27333 is not entered, `copies` is empty, the group check is skipped, `slot` is "" in `_least_rows`; `why.setdefault` changes a message only). A statement over `[0, N)` was always refused before ("does not start at an offset"). It is taken now only as one of exactly two, `v_<t>` then `d_<t>`, over one base and count, with the binding `(lm_v < lm_d) ? lm_v : lm_d`, both marked rows, and `copy_arr_<t>(D, B, N, rd)` as the first call, that method pinned and `B` and `rd` not assigned since.
- The accepted formula is always satisfiable: N is a positive literal, bound and witness share range, receiver and field, the whole line is written again and compared, and the number is one statement's in its method.
- One interplay followed: `_least_rows` steps over accepted `inhale` lines, now a copy's too. A call's group cannot reach past a copy that way: the first call it meets is the copy's, whose arguments are not that group's amount.
- Tried, against a checker of the exact block that I wrote without the lint's code:

| try | texts | result |
|---|---|---|
| one token changed in the group of `least_copy.vpr` (random order; 9,394 of the 20,445 left out for time) | 11,051 | 7,899 refused by `lint_least`; 3,152 taken by it (changes in the other rows), all refused by a later rule; 0 clean |
| lines dropped, doubled, moved, inserted, wrapped in `if` / `while`; statements or bindings without their copy | 1,165 | none clean with an `inhale` outside a complete group; 140 clean ones move or add harmless lines (note 2) |
| those 260 taken texts that are not the exact block, against Commit 2's lint on their base text | 260 | same verdict in all (140 clean, 120 refused) |
| the eight call fixtures: random token changes, and the range rewritten to `[0, N)` in statement, row or both; new lint against Commit 2's | 5,749 | same `lint_least` verdict in all |
| by hand: count 0, swapped fields, unpinned or renamed copy method, a `__wf` method, another tag, `<` for `<=`, `&& false`, another base | 10 | all refused |

- **The battery has ended since the lint-owner's report** (`S/orch/battery-copy.log`, 23:48): 5 files, 113 rows, 4,060 mutants, 0 clean, every one refused by item 7. That closes the open row in `S/lint-owner-report-5.md`.

**The view is the base's text.** On the 32 files of `S/test-mutator-e/vpr` and the 11 `least_copy*` files I took from `S/il-analyst-5/st2` (178 copy statements in 39 of them, no call statement) all 43 lint clean. In all 43 my own inverse (statements out, `perm(B.f)` back) equals the view line by line, and Commit 2's lint is clean on it. So `array_copy_call_problem` (12996, unchanged) still judges `rd`.

`LeastStatementTests` whole, on a copy of p2's scripts: 43 OK (81 s). This includes the two methods the lint-owner had only run alone.

## 2. C1's fix (`src/vir/lower.cpp`)

- **Only off, never on.** The one changed condition is the copy's (8404), from `many_read_atoms` to `many_field_atoms` (13233). Whatever makes the old one true makes the new one true: each `reads_range` or `reads` site the old one counts holds the field in `site_fields` (12788: the same leaves, cells and array parts), and the new one counts that site once. The other conditions are unchanged.
- **Calls untouched.** `least_here` (20224) still asks `many_read_atoms`, whose text did not change. In the analyst's two self-test emissions (`S/il-analyst-5/st`, p1's form, and `st2`, p2's) only `least_copy_other_kept`, its removed smoke twin and the two new cases differ.
- **C1's table is covered.** z1, u2_one, u3_local: `reads` and `owns` of a structure (2, 3, 2 atoms); t3: `reads` of an `int` beside `reads(*s)` (2); t6, t11 (3 each). All reach 2, so no statement. The two self-test cases of these shapes (`reads` + `reads`, `reads` + `owns`) hold no `inhale` in `st2`. The six programs themselves were not emitted with p2.

## Notes

1. **"An owned range beside it is no obstacle" rests on one measured shape** (13241 and 13242; the prepared texts in `S/orch/q1919.md` and `c3-docs.py`). Measured: Audit C's t9, an `owns_range` of `int` beside `reads(*s)`, copy into a local. I found no pair for a structure copied into an owned range of structures (`p[i] = *s` under `reads(*s) && owns_range(p, n)`) or for two owned ranges. If such a wrong program is slow it is fail closed (late, or "did not finish"), never "verified". **Not determined**; settled by one d2/p1 pair of `p[0] = *s;` with a false check behind it. Until then the texts could say "an owned range of `int` was measured".
2. **What the lint does not read around a copy is as before.** `array_copy_call_problem` looks for each row's text anywhere earlier in the method, so `D := S` behind the binding, a row inside `if (true) { }`, or the call outside its `if (D != S)` is clean. Commit 2's lint is clean on the same base texts, and Silicon checks the call's own `requires`. Not Part C's.
3. **The whole-array atom of a global (`owns(g)`) is counted too:** `range_atom_is_element` (13061) reads only the text `owns(`, as the comment at 13082 warns. The comment at 13230 to 13232 and the prepared record text name element atoms and "an `owns_range` is not counted" only. Fail closed; a wording matter. By reading, not emitted.
4. **p2 cites question 1919 and has no text for it:** it stands in `lower.cpp` and the self-test, but not in `internal/` or `doc/`. The texts are prepared (`S/orch/c3-docs.py`, `q1919.md`) and must go in with Commit 3 (invariant 6). The page's sentence speaks of one more object "beside the source"; a local source beside two owned objects keeps the first slot too, which only the record's text says.

## Not checked

- `test_lint_mutate.py`: my run of `LeastClassTests` hit its 110 s limit with no result, so the lint-owner's "3 OK" is not reproduced; the two whole suites were not run.
- Any time of C1, and any program through the prover; the `expect:` lines of the changed tests (still being edited).
- The 9,394 token changes left out, and token changes on other files than `least_copy.vpr`; Audit DL's F1 and F2 hunks, which stand in both trees.
- A copy inside a kept walk's step: by reading only (27726 treats a copy's lines as a call's); no file has one.

Everything I started has ended. I wrote only in `S/auditor-cl/` and this report.
