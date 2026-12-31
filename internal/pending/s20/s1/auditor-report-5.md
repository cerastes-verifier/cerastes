# Audit VL: the lint's 2L in its final form (`git diff HEAD refs/tmp/s20-s1-l2b -- scripts`), S20 session 1

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20/build/s20/s1. Ref 1c2d0311b6, base = HEAD e381ae59c9. Part 1 of the briefing (the trigger in `lower.cpp`) is another instance's: not read here.
Lines are those of `scripts/lint_viper.py` at the ref. [R] = run or read by me, [I] = inferred.

**Verdict: no blocking item. The new rule itself is right, but not ready to land: item 1 (three older rules skip the new rows) and item 2 (it refuses a real text) should be fixed before Commit 2.**
Neither item can give a wrong proof: the rows are loop invariants, and Silicon proves them at the entry and at each back edge. No wrong program that verifies was found.

## Should fix
1. **Three rules of the base's lint are silently lost on every row with the read as trigger [R].** `lint_quantified_rows` turns the row into its slot form before judging it; three other rules parse the raw text, get None, and skip the row:
   - `_first_range_of_row` (16712), used by `lint_offset_loops` L1 (16766): bounds against the `requires` of a range at an offset. `$S/c2/st/fqm_old_offset.vpr:99` with `offset_of(p_p__0) + 3` for `+ 1`, with an upper bound too large, or with two different offsets: new lint clean. The base's lint refuses each of them with the slot as trigger.
   - `lint_body_index_rows` (25854, the parse at 25891): inner counts against the length facts. `$S/audit-vl/p/rowmember.c2.vpr:102` with `j < 4` or `j < 2` for `j < 3`, or member 1 for 0: new clean, base refuses.
   - `lint_copy_source_rows` (17141, the parse at 17162): a row over a local that only an element copy's roots bind. `$S/audit-vl/p/copyroot.c2.vpr`, a row over `t__6`: new clean, base refuses.
   The lines are in real texts today: 6 of c2's 218 files with such rows have the offset form. The seven `rdtrig-*` classes have no mutant with a wrong offset or count, so neither they nor the unit tests show it.
   **Repair, tried on a private copy:** one helper, `r = read_trigger_row(body); body if r is None else r[0]`, called in those three places. The three mutants are then refused, and 65 of 65 emitted texts stay clean (60 sampled c2 files, 5 probes). Add a mutant class for a wrong bound or count, with a fixture that has an offset range and one that has rows of a pointer's range.
2. **A real text of a right program is refused [R].** `$S/audit-vl/p/fnptr.c` (an array of structures with a function pointer member, kept while the loop writes the same field of another local) verifies with c2 and fails its `check` on the base. Its row `{ SLOT.v_fn_.. }` gets "a function pointer value stands where neither a comparison nor an assignment takes it" (38190, record 0076 item 2). It fails closed. No corpus file has the form today (grep: 0), so the lint stays green until the first one does. Repair: let that rule read the same slot form; add the program as a test or fixture.

## Notes
3. No `rdtrig-*` class covers a trigger on another VALUE field (`rdtrig-other-field` writes `d_`), or the read as trigger on a flag, range or permission row. The unit tests do: when I untied the trigger's field from the kept one, and when I let every row kind take the read, `ReadTriggerValuesRowTests` failed and `RdtrigClassTests` stayed green.
4. The lint cannot tell an added row from an old one: a row of a field that no store writes may carry the read, and an added row may carry the slot. Harmless; the record's sentence on which rows have which trigger is checked by the regeneration only.
5. Wrong texts that both lints accept (the base's limits, not new): `guard false ==> row`; the second loop's row at the first loop's label; a count larger than a local array of structures has; another value field; another member literal; bounds that name `k`. All are proved or fail as invariants [I].

6. The lint-owner's report 3 says that five weakened lints each fail both test files. In my own form of three of them I could not reproduce it [R]: with the refusal of two or more sets off, with the bounds check of `read_trigger_row` off, or with its refusal ignored, both test classes stay green, because the older rules still refuse the row. So those checks are doubled, not untested. How the lint-owner weakened them is not in the report.
7. Items 1 and 2 are in l2b, which I audited. The working tree's lint is l3b on top of it, and rule D's rows take the same trigger, so they very likely skip the same three rules [I, l3b not read].

## The briefing's questions
- **One new shape by positive identification: yes [R].** One set of one term, `SLOT.v_T`; binders `k[, j[, l]]` of type Int; exactly the bounds in order; the consequent exactly `SLOT.v_T == old[L](SLOT.v_T)`; an `invariant` that the rules of an array or range place accept.
- **Wrong text let through that the base refused:** by hand, 34 edits. Refused: the trigger on `old`, slot 0, another member, another array, two terms; a bound lost, swapped or in a disjunction; an inner bound lost or an inner count wrong on a local; no label or a later loop's label; `!=`; an antecedent in the consequent; a guard with a labelled `old`; `assert`, `exhale`, `inhale`, `assume`, `requires`, `ensures` in its place, and four statements in the body. The 4 accepted (count 3 of 2, the earlier loop's label, two guards) are accepted by the base with the slot too. A seeded run of 420 further mutants on c2's rows: the only class lost is item 1's offset bounds (12 mutants).
- **A base finding lost:** on base texts none: no file of `$S/base` or `$S/c2` has a `k` row with two trigger sets, and none of the base has a lone read trigger (grep). 109 base files and 151 random mutants of them: the two lints say the same. On the new rows: item 1.
- **c2's texts:** all 218 files with such rows (320 rows) are clean under the new lint, and clean under the base's lint with the slot put back. The other c2 files were not linted by me.
- **Mutant classes:** the lint-owner's log shows 7 classes x 188 mutants, none clean (read, not re-run). My run of the two test classes: OK. Gaps: items 1 and 3.
- **Rule D (`li_`): not in the diff [R].** No `inhale`, `assume` or axiom is admitted by the diff.
- **Fixtures: they are what `$S/frozen/c2` emits [R].** `member_array` and `member_matrix` (C23): `.vpr` byte for byte, maps equal once the path is cut to the bare name, as the README says. `guarded_range`: `.vpr` and map byte for byte `e1e2c1_owning_loop` of a fresh run of c2's self-test binary (6,227 cases, 0 problems).

## Not run, and my slips
- Not run: the whole lint suites, `run_selftests.py`, `check.sh`, the lint over the whole of `$S/c2/vpr`. Probes in C23 only.
- The two verifier runs of `fnptr.c` (one after the other, through memrun) started while `pgrep -c java` said 20, so the machine was briefly past its limit of 20. Two of my commands held a `cd` (to the worktree and to /tmp); neither changed the session's directory or any file. Nothing in the repository was written; my files are in `$S/audit-vl/`. No process of mine is left.
- No counsel, no advisor.

Evidence: `$S/audit-vl/`: `m1.py` (offsets), `m2.py` (counts), `m3.py` (copy roots), `m4.out` (218 files), `m5.py` (420 mutants), `m6.py` (hand mutants), `m8.py` (base texts), `m10.py` (the repair), `weak.sh`, `p/` (probes).
