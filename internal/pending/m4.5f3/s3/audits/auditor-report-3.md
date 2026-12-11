# Auditor report 3: Audit GL (M4.5f3 session 3, Part G's lint rules G1 to G4)

Snapshot `640a3eee` (`refs/tmp/f3-s3-snap-gl`), read in the worktree `m4.5f3-audit-gl`. Oracle: the base lint at `6cbd327f`. I checked that `lint-owner/base/scripts/*.py` is byte-identical to `git show 6cbd327f:scripts/...` [R]. Probes and outputs are in `build/m4.5f3/s3/audit-gl/`: `mkprobes.py` and `mkprobes2.py` (edits of the il-analyst's `st4` outputs, with the map rows shifted), `probes/`, `probes2/`, `probes3/`, and the lint outputs `new.out`, `new2.out`, `new3.out`, `base.out` and `sample.{new,base}.out`. No Silicon was run. I ran at most one JVM at a time, all of them finished, and none is still running.

## Verdict

- **Blocking (1):** G4 accepts a getter unit inside `old(...)` in an `assert`. The base refused this shape, and the encoder never writes it. The guard and the getter read the pre-state, while the held row reads the current state.
- **Should fix (1):** G2 identifies an assignment by its exact spacing, so other spacings of an assignment to a sequence ghost escape it.
- **Notes (6).**

Answers to the briefing's questions:
- **Weakening of older rules.** I found none outside the new shapes [R, on probes and a sample].
- **Equivalent mutants.** Four of the six are equivalent: two I reproduced [R] and two I argued [I]. The `?` precondition one is equivalent only for well-typed Viper. The `seen` "mutant" was the identity edit, so it tested nothing.

## Findings

1. **Blocking: a G4 unit under `old` is admitted.** Location: `scripts/lint_viper.py:17326` (the residue check of `lint_ghost_locals`), with `ghost_getter_units` at `:17165`.
   - Probe `audit-gl/probes/g01_unit_in_old.vpr`: `assert v_g__1 == old((perm(P_nodes__0(v_n__0)) > none) ? pg_node_values__2(v_n__0) : sq_empty())`, with the held row `assert perm(P_nodes__0(v_n__0)) > none` right above. It is **clean** under the new lint [R].
   - `probes2/g22_unit_old_both_sides.vpr` is clean too [R].
   - The base refuses line 129 of g01 (the `> none` guard is no equality guard) [R, `base.out`], so this shape is newly admitted.
   - The residue after the units are replaced is `assert v_g__1 == old(__U0)`. The residue check refuses only `perm(`, `pg_` and predicate names, so `old` passes. The grammar that refuses `old` (`g17` and `g20` are refused [R]) runs on assignments only, never on `assert` lines.
   - Why it is unsound [I, Viper semantics]: inside `old(...)`, both `perm(P(a))` and `pg(a)` are evaluated in the method's pre-state. The held row checks only the current state. A `check` over a getter whose instance is held now but not at entry would therefore take the default (`sq_empty()` or `0`) silently and could verify.
   - The encoder never writes this: `cerastes::old` stands only in `ensures` (`src/backend/diagnostics.def:32`, `old_outside_ensures`, reported at `annotation_checks.cpp:718,726`). The `old(...)` getter shapes that ensures produce are return-tail rows with equality guards, which `lint_pg_applications` reads with the contract's held pointers. Owned lines skip that rule (`:8482`).
   - The labelled form `old[l](...)` is refused by an older rule [R, `probes2/g19`].
   - Fix: refuse `old` on an owned line (the residue check), and add a must-fail twin in `GhostLocalTests`. The tests have `old` only in an assignment (test diff line 214).
   - Not determined: whether the encoder can be driven to emit it. A C file with `check(cerastes_old(node_values(n)) == ...)` run through `build/cerastes verify --keep-vpr` would settle it. That needs Silicon, which this audit's briefing excludes.

2. **Should fix: G2 is keyed on exact spacing.** Location: `GHOST_ASSIGN_RE`, `scripts/lint_viper.py:16952`, `^\s+(?P<n>v_…__k) := (?P<rhs>\S.*)$`.
   - These assign the sequence ghost and are read by no Part G rule, all clean [R]:
     - `v_g__0:= …` (`probes/s05d_no_space_before.vpr`)
     - `v_g__0 :=  …` (`s05a`)
     - `v_g__0 :=  old(sq_cat(…))` (`s05f`)
     - `v_g__0 :=  sq_cat(v_g__0, sq_one((-7) \ 2))` (`probes2/s13_bypass_floor_div.vpr`)
     - `v_g__1 :=  sq_one(loc(member(v_n__0, 0), 0).v_int)` (`probes2/s16`)
   - The single-space form of s13 is refused by the grammar [R, `probes2/s14`].
   - G2's docstring (`:17256`) says that "a line in a method body that is not an assignment of that shape does not assign it". Nothing enforces that.
   - Severity: what gets through is what an ordinary local's assignment admits, and record 0074 item 19 says a ghost assignment is an ordinary one. For example, `v_x__1 := (-7) \ 2` on a real `Int` local is clean too [R, `probes2/s15`]. That is the base's documented limit on `\` (`:68-75`). So this opens no new unsound class beyond the base [I]. It does make G2's grammar (no `old`, no field read, no `\`) optional.
   - Fix: refuse any line where a ghost sequence local's name stands before `:=` (any spacing, or one target among several) unless `GHOST_ASSIGN_RE` matches. Add twins.

3. **Note: G3 identifies the invariant by its prefix.** Location: `GHOST_SQ_IN_ANY_RE`, `:16955`.
   - `invariant (sq_in(v_g__1, 0, 0))` is clean [R, `probes/l02_inv_parenthesized_zero.vpr`]. None of G3's checks ran on it: bounds, assigned in the body, map text.
   - It is harmless [I]: Silicon checks every loop invariant on entry and on preservation, so a too-strong range fails and a too-weak one only loses facts.
   - In the same way, any standard range passes for any element type (`probes/l01_inv_uchar_range.vpr` is clean [R]). This agrees with the lint-owner's finding 1.
   - Suggested: match `sq_in(<ghost seq local>,` anywhere on an `invariant` line.

4. **Note: ghost-to-real flows are not policed by the lint, by design.** These are clean [R]:
   - a real `Int` local assigned from a ghost (`probes/s01_real_local_from_ghost.vpr`)
   - a branch to `l_end` on a ghost value (`s02_goto_on_ghost`)
   - a heap write of a ghost value (`s08_heap_write_from_ghost`)
   - a guarded getter unit assigned to a real `Int` local (`g11_unit_into_real_int_local`)

   Record 0074 item 19 makes a ghost local an ordinary local for the lint, and item 18's back-end sweep is the only net. Real locals and `Int` ghost locals share the `v_<name>__<k>` names (e.g. `v_i__0` in `ghost_seq_loop.vpr`), so the lint cannot tell them apart. If a second net is wanted, the lowering could give ghost locals a distinct prefix. This is not a regression.

5. **Note: the equivalent mutants (lint-owner report, "Mutation battery").**
   - `d.has_body`: equivalent [I]. A bodyless `Decl` has `body_line = 0`, so the scan starts at file line 1. The first non-blank code line there is a top-level declaration, which ends the run.
   - `^  var` → `^\s*var`: equivalent [I]. `re.match` anchors at the start, and `GHOST_VAR_ANY_RE` already ends the run at any other indent.
   - The `?` precondition (`if True:`): equivalent only for well-typed Viper [I]. A difference needs `(perm(P(a)) > none) X pg(a) : d` with a one-character operator `X` other than `?`, which is ill-typed, so Silicon refuses it.
   - `PG_NAME_RE`: equivalent at the file level [R]. In `probes3/m25_getter_name_without_id.vpr`, the declaration `function pg_node_values` is refused by the older rule at line 84 ("a function whose name starts `pg_` is a `pg_<name>__<id>`").
   - `len(inst_args) != len(instances)`: equivalent [I]. A shorter `inst_args` shortens `want_parts`, and the comparison of the parts then fails anyway.
   - The `seen` mutant (`lint-owner/mut1.py` line 46) replaces the text with the identical text [R]. No mutant of `seen`'s per-loop scope was run. No fixture has one sequence local's `sq_in` invariant in two loops (only `ghost_seq_loop.vpr` has one [R]). A hoisted `seen` would over-refuse, which fails closed. Add a clean twin with two loops.

6. **Note: what the differential shows.**
   - The base corpora (`base/vpr`, `base/selftest`) are clean under the base lint, so "0 newly refused" there tests for false positives only. It cannot show that an older rule weakened.
   - Probes: every line the base refuses and the new lint admits is one of the Part G shapes [R, `base.out` vs `new.out`]: the `Seq[Int]` declaration, the `> none` guard, a getter in an assignment, and (finding 1) `old` around the unit.
   - Reading the code [R]:
     - The hooks skip only `lint_pg_applications` on owned lines (`:8482`) and the default deny of `lint_predicates`. `classified` (`:6170`) has one consumer, `:6678`.
     - `lint_predicates` returns `body_lines | forperm_lines` (`:6684`), so owned lines do not widen `lint_heap_token`'s skip set.
     - The D4 lines exempt from the bracket gate match `^  var v_…__k: Seq\[Int\]$` exactly, with nothing else on the line.

7. **Note: shapes the briefing asked about that are refused [R]** (counts in `new.out` / `new2.out`):
   - an `inhale` of a ghost fact (`s03`, `s04`)
   - a `Seq[Int]` local in a `__wf` method (`s07`), not at the method's top (`s09`), or declared twice (`s10`)
   - guards `>= none` (`g02`) and `== write` (`g03`)
   - a held row that is missing (`g04`), after the statement (`g05`), on another predicate (`g06`) or over another argument (`g07`)
   - a unit in a `requires` (`g08`), an `inhale` (`g10`) or an `invariant` (`probes2/g21`)
   - two units on one line with one not held (`g09`)
   - quantifiers, with or without shadowing (`g12`, `g13`)
   - a held row mapped as `check` or with no map row (`g15`, `g16`)
   - `old` in an assignment (`g17`, `g20`)
   - G3 with a conjunct, odd spacing, or twice (`l03`, `l04`, `l05`)

   Clean and harmless: two held units on one line (`g18`). `assert X || true` (`g14`) is the general limit that the lint reads no check semantics; it is not specific to Part G.

8. **Note:** item 17's lemma-call argument with a getter is refused, which fails closed: G4 owns only `assert` and assignment lines. It is not in the lint-owner's deviation list [I].

## Reproduced [R] and not reproduced

**Reproduced:**
- The base copy is identical to `6cbd327f`.
- All 26 `st4/ghost_*` files and the 6 examples are clean under the new lint (282 files clean, with a sample of 150 files from `base/vpr` and 100 from `base/selftest`).
- The base refuses exactly 18 lines in 10 `st4` files (the lint-owner's "18 gone in 10 files"), plus the examples.
- The 250 sampled base files are clean under both lints.
- `mut1b.out` (the second pass, 17 mutants, 1 survivor: the `?` precondition).

**Not reproduced:**
- the full differential over 19102 files
- the 2196-test run of `test_lint_viper.py`
- the 74-mutant first pass (it is not on disk)
- `test_lint_mutate.py` and `test_viper_tokens.py`
- whether the encoder can emit finding 1's shape (it needs Silicon)
