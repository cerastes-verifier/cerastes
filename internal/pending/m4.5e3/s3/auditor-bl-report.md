# Audit BL: the lint's rules for Part F1b (snapshot 4013d515a9, lint_viper.py sha256 7d5da0895164; base f7956220ce)

**Verdict: BLOCKING, three items.** Each is a gap of the second net: planted Viper that lints clean and that Silicon then verifies for a wrong program, with no rule and no must-fail test behind it.
None is a wrong verdict of the tool: every unplanted program below reports its error. Scalar rows: nothing looser found.
`A` = S/auditor-bl (programs `A/c`, planted Viper `A/v`, scripts `A/p`). Lines are of the snapshot's `scripts/lint_viper.py`, by function name. "Legal files" = the 235 emitted files with a leaf table (tests, examples, `fqm*`; S/frozen/b2's text).

## Blocking
**B1. Presence is per leaf term, not per read: the rows of a second read of the same member may be gone** (`_loop_problems`, `_check_problems`, `check_group_lines`).
`framed`, `flagged`, `bounded` and `flags` hold a term's text once for the whole loop or group. A flag line must match a framing row, but no framing row asks for its flag line, and nothing ties a clause to its own rows.
A `check`'s group also runs up through the fact row of the `check` before it, whose flag row then serves both. A lowering that writes a member's rows once and skips them for the next read makes exactly this text.

| plant (rows of the second read dropped) | program | error before | Silicon on the plant |
|---|---|---|---|
| second `check` over a wider range: its flag rows | `A/c/two.c` | `uninitialized` | verifies (`two_p1`) |
| second invariant over a wider range: its flag lines | `twoloop.c` | `uninitialized` | verifies (`twoloop_p1`) |
| the same: both framing rows and the flag line | `twoperm.c` | `permission` (both runs) | verifies (`twoperm_p1`) |
| one clause, `k == 0 ? p[k].x .. : p[k].x ..`, a loop and a `check`: all rows of the second read | `one.c` | `permission`, `uninitialized` | verifies (`one_p1`) |

- Item 11 does not list it: "that it is there at all (**but the rows of a loop and a `check` over a leaf: (5), presence**)" says the opposite.
- Carrier: none. In 221 emitted files (`A/p/carr.py`) only `fqm_loop_pairs` and `fqm_loop_pairs_wrong` ask one member's flag over two conditions; the second expects `invariant-preserved` and still fails with the line dropped (run, `pw_p`).
- `lint_mutate.py` leaves the case out: `fq-leaf-loop-flag` and `fq-leaf-loop-row` drop a row only where it is the read's only one ("of two flag lines of one read, one dropped leaves the other"). The survivors were known there and not reported.
- Repair, tried in `A/p/proto.py`: (a) a `check`'s group ends at the fact row before it, and per group the flag rows and the `d` `wildcard` rows are the same set of (term, conditions); (b) in a loop the entry rows, end rows and flag lines are the same set of
  (term, prior, conditions), but for a row `==> false`; (c) a clause has a flag line for each member it reads between the clause before it and itself. 0 hits on the 235 legal files, but for (b)'s exception (`forall_struct_loop_member_false_alarm`, both modes).
  It refuses the first three plants and not `one_p1`: two reads in one clause, the second's rows all gone, still pass. That rest needs a sentence in the list and a must-fail test; `one.c` can be it.

**B2. A `?:` condition `false` is admitted beside ANY row `==> false` of the loop, not the row of that read** (`_false_covered_by`, `under_path`: `mine <= theirs`).
A clause's antecedent is the type's range alone, so every reporting row over the same root and binder contains it, whatever its path and leaf. The covering row may be true of every element because of its own path, and it reports another member.
- `A/c/dumr.c`: `p[k].x == 0 && (c == 0 || p[k].y == 0)` over a global array, `x` held through `q->x` and `r->x`, `y` not held, `c == 0`. The loop stores 7 in `x`: `invariant-entry` or `-preserved` at the clause.
  With the held read `x` turned into its dummy (`.. && false ? x : 0`) in the clause and its copy: lint 0, Silicon verifies (`dumr_p1`). The base's text rule refuses such a condition always.
- Item 11 (5) does not admit it: `D'` is to be among the line's own conjuncts, and here it is the reverse. The general limit "is not its dummy" is listed, but its carriers have no unheld sibling beside the held read.
- Carrier: none. No loop of the 221 files has a held and an unheld member (`A/p/carr.py`).
- Repair, tried: the covering row's own leaf (its first set) is the member that the `?:` reads, in both runs. 0 hits on the 235 legal files; it refuses `dumr_p1`. The path is then still not compared (lint-owner2's open point): a row narrowed alone is refused by the conditions rule.

**B3. "Asked over the same conditions" does not see two kinds of conjunct** (`_reach`): every conjunct that tests a slot and every conjunct that mentions `len(block_of(` is taken out before the comparison.
Lints clean, added to a loop's flag line: the test of ANOTHER place of the loop, or one half of it; `len(block_of(X)) <= 0`; the bound negated. To a `check`'s flag row: any slot test (`offset_of(slot) < 0`), `len(block_of(X)) <= 0`. To a bound line and a framing row: both kinds.
- `A/c/twop.c` (a local array with two elements unwritten, beside an owned range): `uninitialized`. Flag lines narrowed by the range's test (`twop_p1`) or by the length (`twop_p2`): lint 0, Silicon verifies.
- Item 11 (5) says "the flag line's conditions are those of a framing row of its leaf". The list's "no further conjunct narrows" has a carrier for the length (`forall_struct_loop_leaves_wrong.c`: run, its `uninitialized @ L121` becomes `invariant-entry`),
  and none for the other place's test: no must-fail test expects `uninitialized` in a loop with two places.
- Repair, tried in `A/p/proto2.py`: a flag line's conjuncts are exactly those of the framing row in each run, plus that row's own test, plus the exact bound; a bound line's are exactly the framing row's. 0 hits on the 235 legal files; it refuses `twop_p1`, `twop_p2`, `uw_p`, and it closes S1.
- lint-owner2's proposal 5 ("strike: no row names a slot's block in a framing test .. more is proved, not less") is right for a consequent and wrong for an antecedent, where such a test hides elements. Keep the sentence for the antecedents.

## Should fix
**S1. Legal text refused (fails closed).** A loop whose only place for the member is one cell held under an amount: `_reach` leaves `(kv_.. > none)` in the flag line's conditions and the framing row has none. `A/c/dumq.c` as the tool emits it: refused at the flag line. The corpora have such a cell only beside a second place.
**S2. The rows of a read that names no binder (`p->m`, `p[r].m`) are not asked for.** Both framing rows and the flag line dropped lint clean (`forall_struct_loop_binder_free.c`, `leaf_loop_arrow`). Carrier for the framing rows: that test (run: its error is lost and the file verifies).
None shown for its flag line. Item 11's presence sentence and list must say so.
**S3. Item 11 (5) against the code**, beside B1 to B3: lint-owner2's points 1, 3, 4, 6 and 7 are right as far as I read them; the text in the snapshot does not have them.

## Notes
- N1. `body_root_types` also types a root on a `requires` or `ensures` line: `requires .. loc(block_of(v_p__0), q0) ..` was refused by the base and lints clean now (6 of 748 mutants, all of this kind). Silicon refuses the file (run, `n1`: undeclared identifier), so it fails closed. Use the body's types on body lines only.
- N2. A place row with the amount `none` counts as a place (`loop_leaf_places` excludes `wildcard` alone; its comment says "a named one"). By reading, the clause's own read then has no permission and Silicon says so.
- N3. A clause that triggers on a member and reads the literal `0` in its place, with all its rows gone, lints clean (the listed "is not its dummy"). A rule closes it with 0 hits on the legal files: a clause reads each member it triggers on, or both runs hold that member's `==> false` row (`A/p/proto3.py`).
- N4. `_loop_place_frames` admits a test with only a part of a cell row's guard where the row has no amount (a wider test). No emitted row has that form (all 23 guarded cells have an amount).

## What held
- **Cover by implication** (`_implied`, `_truth`; the newest part): 21 shapes, nothing derived that does not follow; `D'` following from the line's conjuncts is sound. On `leaf_loop_noatom_guard`, 10 faults on each of the 6 reporting rows (dropped, made vacuous in 5 spellings, `false` prior, `exhale`, a statement after it, a literal `false`): 60 plants,
  56 refused. The 4 clean ones are the second read's row with `&& false` or a false prior: an earlier, wider row of the same state reports the element.
- **(1)** Framing rows: 16 consequents on a two-place row (one place, order, doubled, ends crossed, `|| true`, `&&`, `?:`, place tests without a slot, the formal's slot), the place's row gone or shortened, four cell tests: all refused. Battery (`A/p/bat.py`, one change a line, 11 fixtures): 2,574 mutants, 2,159 refused;
  the survivors that weaken a row are B1's, B3's or listed kinds (a clause's or obligation's consequent, a prior, a `check`'s bound, null, liveness and `wildcard` rows of the value).
- **(3)** `wildcard` on `requires`, `ensures`, `invariant`, a framing or flag row, and as `exhale`, `inhale`, `assume`: refused everywhere (43 plants).
- **(4)** Trigger sets dropped, merged, doubled, crossed between binders, over the slot, absent: refused, but for an obligation line of `leaf_loop_pairs` triggered on the slot (it reads no member; no effect).
- **(5)** 16 scalar loop files, 1,241 cases, base against new: 0 looser, 0 stricter. Contract fixtures of F1a: 748 mutants of 11 fixtures, 6 looser (N1), 0 stricter.

## Not covered
The whole corpora and the full suites (someone else's), `test_lint_mutate.py`; the C++ texts beyond the 235 files; three binders; nested loops beyond one fixture; `old(..)` of a member (refused by name until Part A2); the VIR self-test's `check` cases as mutants. The repairs were tried in scripts beside the lint, not in it.
19 prover runs, all through `memrun`, one at a time; no process of mine is left. No `counsel` or `advisor` call. No permission denied.
