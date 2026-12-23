# Audit L, third round (S16 session 1): the last lint fixes and lane C's two hunks

Auditor L3, 2026-12-22, 21:56 to 22:14 UTC. Read: `git diff 7dcb1bcd465b 7072a9ac6973 -- scripts/lint_viper.py` in `S/audit-l3-wt` (whole), the
new tests' names and ablations (grep), not `lint_mutate.py`'s diff. `S` = `build/s16/s1`, `A` = `S/audit-l3` (every probe, script, log),
`N` = `S/audit-l3-wt/scripts/lint_viper.py` (sha256 baa871b2ea77 = the s16 worktree's file = `S/lint-owner-4/final.sha256`), `L2` = round 2's
lint (`S/audit-l2-wt`), base = `S/base-wt/scripts/lint_viper.py`. [R] = output I produced or code I read this session; [I] = inferred.

## Verdict: passed with should-fix under the briefing's rule; ONE DECISION for the orchestrator (finding 1)

Round 2's findings 1, 2, 3 are closed for every text round 2 gave and for what lint-owner-4 was asked to build; no emitted text is refused;
lane C's two hunks let nothing wrong through that I could write; `lint_mutate` shows no regression. **But finding 1 below is one edit, in an
assumed position, lint clean, and Silicon VERIFIED a wrong program with it.** The only criterion of the briefing that makes it a note is
"the base lint has it too", and that holds of every text of the routing rule (the rule is new in S16; round 2's blocking finding was base-clean
too). **Blocking list: none if that criterion is meant to cover S16's own rules; finding 1 if it is not** (it is the same class as round 2's
finding 1, and the closure measured below refuses no emitted text). I do not round this either way: it is the orchestrator's call.

## Findings

**1. Should fix (blocking by round 2's standard; a note by the briefing's "the base lint has it too"). A routed read whose then-arm reads a
cell that is no leaf is never judged** (`N`:16986: `continue` unless the then-arm reads `loc(member(..)).v_F` or is a conditional on `res`).
With round 2's names (`SA`, `SB`, `LEAF`, `CELL`; `testdata/s16/route_cell.vpr` line 56):
- `((LEAF) ? p_p__0.v_int : res.v_int) == 5` (the chain replaced by the read of the parameter's cell, one edit; where `res` is a leaf it states
  a fact of `*p`): base clean, `L2` clean, **new clean** (`A/n1/n1_then_cell`, full lint, three lints: `A/n1.*.tsv`, `A/n1k1.l2.tsv`; unit
  level `A/unit-probe.out` u3). [R]
- Under Silicon [R] (`A/sil/`, `A/sil.log`; round 2's `collapsed_control.vpr`, a2's Viper of `S/audit-l2/p/collapsed.c`, with the caller's
  check turned BY HAND in the Viper, lines 128 to 130, into the one of `if (q == &v.a) CERASTES_CHECK(c == 5)`; not regenerated from C):
  `n1_control.vpr` reports the check (`assertion.false @ L130`); `n1_then_cell.vpr` (the same with the one edit at line 56) is lint clean and
  **VERIFIED**.
- Also clean, the same hole [R]: then-arm `6` (`n14`; the clause is `false` where a leaf covers), a static's cell (u8), `((true) ? p.v_int :
  p.v_int)` (`n11`), the first build's condition with the cell's read (`n13`).
- Closure, measured [R] (`A/closure.py`, `A/closure.out`): in `S/edg-backend-4/abc1` (`vpr` and `st`) the `ensures` hold 50 distinct
  conditionals with else-arm `res.v_F`; the present marking identifies 50, misses 0. So "a conditional of an `ensures` with else-arm
  `res.v_F` is a routed read" (at least in a method whose cover has a leaf term) refuses no emitted text; about two lines at `N`:16986, a
  class (the chain replaced by another cell's read) and the pair above as testdata. [I] Under a leaf cover the lowering routes every `*r`, so
  no user text has a bare `res.v_F` else-arm there; `lower.cpp` not read for it.

**2. Note (fail closed; new in this diff). The wider marking refuses a right text.** `((c) ? SA.v_int : res.v_int) == 5`, what a contract
`(c ? s->a : *r) == 5` gives where `s` does not cover `r` (no cover, or a cell's cover only): new refused ("a routed read of `*r` stands
under ..."; `A/unit-probe.out` u1, u2) [R]; `L2` reports nothing of it [R: 0 problems] and the base has no such rule. None is emitted today (0 of the 50
above; sweeps below 0 problems), so nothing is refused now; the first test with such a contract turns the lint red. One condition settles
this and finding 1: mark by the cover having leaf terms, not by what the then-arm reads.

**3. Note (two edits each; base clean). Finding 1's fix knows the leaf read by its spelling.** Clean under the new lint [R] (`A/n1/`):
`((LEAF) ? (SB).v_int : res.v_int)` (`n2`: round 2's blocking text `r3` with one pair of parentheses; the same formula, which Silicon
verified in round 2 [I: not run again]), `loc(member(p_s__1, 1),0).v_int` (`n12`, a space dropped), `(let x == (SB) in x.v_int)` (`n17`),
and the collapsed chain with the else-arm `(res).v_int` (`n3`), `((true) ? res.v_int : res.v_int)` (`n19`), `(res.v_int + 0)` (round 2's
`r25`, still clean). Finding 1's closure takes the first three; the else-arm respellings stay (two edits).

**4. Note (two edits in two clauses, as c12 was; base clean). The carrier is still lost from view when its POINTER is respelled**
(`N`:16843 to 16848: `carriers` and `places` are keyed by the pointer's canonical text). Carrier `acc(loc(block_of(loc(block_of(PE),
offset_of(PE))), (-1)).tok)` (an equal pointer) or `block_of((true ? PE : PE))`, with the guard `(false)` on the `res` clause: new clean
(`A/k1/k1_*`, `k2_*`) [R]. Not run under Silicon; [I] the outcome of round 2's `drop_c12_carrier_hidden_false` (verified). Round 2's own
texts (the null test respelled: `c12`, `c12b`, `c12d`, `c12e`) are refused. Closure not measured: the pointer of a block clause not read
from `res` is a place as the lowering writes one.

**5. Note (base clean; the one Silicon run failed closed). The `res` clause turned into the parameter's.** One edit, `res` -> `p_p__0` in
the token's pointer of the `res` clause (`A/k1/k9`, `carried.vpr` line 41): new clean [R]; `places` (`N`:16845) is built from the `res`
clauses, so with none left nothing is judged, and note 5's rule (a second clause of the parameter's pointer) does not see this second
clause. Under Silicon on `owning_cover_mixed_nobody_leak.c.c23.vpr` of abc1 (`A/sil/k9m_res_token_turned_param.vpr`): **errors**
(`wellformedness:insufficient.permission @ L49`), so fail closed there [R]; whether a file exists where it verifies is **not determined**
(the `_carried_drop` twin requires `p == NULL`; it would take a twin whose parameter may be non-null). The token replaced by `true`
(`k10`) is clean too: the battery's `row-dropped` class (31 of 56 clean new, 23 base). Closure measured [R] (`A/closure.out`, M2): in abc1's 51
covered methods without a body the 12 block clauses not read from `res` all stand under null tests only, once: that rule refuses 0 today
and refuses `k9`.

**6. Note. Ablations of findings 2 and 3 patch out the whole `lint_cover_guards`** (`test_lint_viper.py`, the two new cover tests): they
show the rule refuses, not that the new lines do. The sharper ablation is `L2` on the same texts, which I ran: clean there, refused here.

**7. Note, not determined. Blanked rows in a loop that holds a predicate instance.** With `blank_ok` such a loop is read and its blanked
rows are not seen by "a predicate loop carries nothing but its holders"; before, the file was refused whole. The lint-owner reports the front
end rejects that program (`S/lint-owner-3/b/p/predlit.c`); I did not reproduce it. If that rejection is ever lifted the lint no longer
stands behind it; two lines would keep the old refusal for a loop that holds an instance.

## The briefing's three items
1. **Round 2's findings 1, 2, 3: closed as reported** [R]. Round 2's 93 mutants again, full lint, `L2` against new (`A/re-*.tsv`): refused
   now and clean under `L2`: `r3`, `r3b`, `r3c` (the first build's condition over one leaf), `r28`, `r30`; `g1` to `g6` (the extra
   antecedent); `c12`, `c12b`, `c12d`, `c12e` (the respelled carrier); `s5`, `s6`, `s10` (note 5). Still clean: `r14`, `r26` (out of a
   text rule's reach), `r8`, `r22`, `h2`, `h3` (round 2's finding 4, older), `r25`, the twelve `q73_`/`q140_` (note 6, a body's
   assignment: a CHECKED position), `u1` (base too), and the right ones (`r0`, `r9`, `f0`, `f1`, `f9`). Mine, refused [R]: a chain ending in
   the cell, starting with it, `(SB.v_int + 0)`, `old(SB.v_int)`, a one-leaf condition or a bare `res == SB` against the two-leaf cover, the
   else-arm another cell (`n4`, `n9`, `n10`, `n15`, `n16`, `n18`, u9); a third antecedent `(false)`, the two antecedents swapped, `||
   true` inside the null test, the parameter's null test for the pointer's own, the carrier under `!(false)`, with an amount, under a
   `perm` test, a carrier whose last arm is the `res` pointer (`k3`, `k4`, `k6`, `k14`, `k11`, `k12`, `k13`, `k2b`). Clean and wrong:
   findings 1, 3, 4, 5. **Nothing emitted refused** [R]: rule level (round 2's `sweep.py`) over all of abc1 (12,996 + 4,890 files) and ab1
   (12,944 + 4,867): 0 problems; the FULL new lint on 146 files of abc1 (every routed read, a quarter of the covered outputs, samples of
   lane C's and of predicate loops): 0 refused (`A/sample.tsv`; its one refused line is a `.vpr.map` my list held by mistake, linted as
   Viper: mine, not the lint's). The S16 test classes: 30 + 1 tests OK (`A/unit.out`, `A/unit-lm.out`).
2. **Lane C's hunks.** (a) [R] (`A/s2/`, `A/s2.rule.new.tsv`, on `ro_split.vpr` line 138; the base refuses the file itself, so every text
   here is one the base refuses). Admitted: the emitted split, a second one after it, the operands swapped, one variable twice, another
   pair of `Ref` locals, a split before the rows as well: each has an empty body and compares two declared `Ref` variables, so it reads no
   heap and changes no state. Refused: a filled body on the line or over three lines, `else` on the same or the next line, `elseif` on the next, a
   statement after the split on its line, an `exhale` on the next line, `!=`, `true`, `null`, `Int` operands, the `Int` result `res`, an
   undeclared name, `lvloc(block_of(..))` operands (the lint-owner's deviation: fail closed), `{}`, a split after a return's rows.
   Admitted only while rows wait: `N`:21240 [R, read]. "The holder's rows in another method": `pending` is per body and dropped at its end
   (`N`:21243) [read, not probed]. I found no wrong text it lets through. (b) [R] `viper_loops(.., blank_ok=True)` (`N`:15163) only lets
   the header go on over blank lines: read, every loop read without it is read the same; measured through the full lint on the 146 files
   (`A/sample.out`): 737 calls, 177 loops without, 179 with, 0 lost; the 2 more are `s16c_t_loop_continues.vpr`'s. A dropped or blank
   invariant is a CHECKED position. Residue: finding 7.
3. **`lint_mutate`, one run** [R] (`A/lm.out`, 325 s): `--new S/audit-l3-wt/scripts --base S/base-wt/scripts --scope contracts
   --max-per-class 2 --jobs 1 S/lint-owner-4/lm S/lint-owner-3/lm2`: 28 files, 28 clean under the new lint, **regressions 0, clean mutants
   of expected classes 0**. New classes: `s16-route-chain` 18 of 18 refused (6 clean under the base), `s16-cover-antecedent` 10 of 10,
   `s16-carrier-respelled` 10 of 10, `s16-split-filled` 2 of 2, `s16-split-operand` 2 of 2 (at the rows' line). Every `lend-`, `held-`,
   `ro-`, `lit-`, `arg-`, `av-`, `ch-` class: 0 clean (the control `arg-live-comment` aside). What the count covers: the base lint judges 18 of the 28 files clean
   (`A/lmfiles.base.tsv`); on the other 10 (S16's own text, the two hunks' four files among them) it refuses the file itself ([I] and so its mutants), so no regression can
   be counted there, and the generic classes show more clean mutants new than base for that reason (`ensures-false` 22 against 19).

## Not checked
- `test_lint_viper.py` and `test_lint_mutate.py` whole: lint-owner-4's logs (104 OK; the other still running at 21:56) stand unreproduced,
  and his report 6 did not exist when I read. I ran 31 tests.
- The full lint over all of abc1 (edg-backend-4 runs it now); C++20 forms of my mutants; `lint_mutate.py`'s and the tests' diffs line by line.
- Records 0055, 0054, 0067, 0075 and question 793 were not read: "CHECKED position" is applied as the briefing words it.
- Under Silicon: findings 3 and 4 (inferred from round 2's runs), `k9` on a file whose parameter may be non-null, `k10`.
- `predlit.c` (finding 7); other `viper_loops` callers without `blank_ok` (the lint-owner's open deviation).

Runs: 3 Silicon runs under `lane-b.slot`, one at a time (4 to 5 s each): `n1_control`, `n1_then_cell`, `k9m_res_token_turned_param`. No
regeneration. Nothing written outside `S/audit-l3/`, this report and `S/auditor-l3-state.md`. No process of mine is left (the `lint_viper.py`
runs over abc1 that name `audit-l3-wt` are edg-backend-4's).
