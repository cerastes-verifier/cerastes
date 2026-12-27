# Audit T (Fable): Part F1a of M4.5e3, members of the indexed element under a quantifier in contracts

Snapshot `8af7c046ed02619b11cdc32ef9c93c193b6efe81` (refs/tmp/e3-s2-f1) against base `fbbfcbde7d`; frozen binaries `S/frozen/f1` and `S/frozen/base`
(S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2`). Scratch: `S/auditor-t/` (programs `p/`, logs and Viper `out/`, `outcpp/`).
Time used: about 80 of 120 minutes. One verifier run at a time, through `S/tools/memrun`. Nothing of mine is left running.

## Verdict

**PASSED. No wrong program and no wrong contract verified. UNSOUND: none found. BLOCKING: none.** One should-fix (test coverage, invariant 2), five notes.

263 C and C++ programs of my own on the frozen f1 binary: 111 reported at the row they should fail at, 118 refused with a diagnostic, 34 verified, and each of the 34
is a control or a well-formed contract with an empty claim (list at the end). No internal error, no timeout, no tool failure in any log.

## Issues

### SHOULD-FIX

**1. Two framing rules of record 0082 item 4 have no must-verify and no must-fail test (invariant 2).**
- `src/vir/lower.cpp:17399-17411` (`fq_leaf_site`, the `site_has_arrays` loop): "an array part of structures: its first slot over the declared count".
- `src/vir/lower.cpp:17337-17354` (`fq_leaf_cell` with `before > 0`): "the object at the steps before the leaf path" where that prefix is not empty: a cell atom of an outer
  structure that holds the element's structure by value, and the same through `fq_leaf_block` (17415).
- What exists: `fqm_cell_frames_leaf`, `fqm_cell_other_leaf_fail`, `fqm_block_frames_leaf`, `fqm_block_past_fail`, `fqm_other_type_site_fail` in
  `src/viper/selftest_cases109.inc` all use the element's own structure (prefix empty); no `fqm_*` case has an array member of structures (`array_of(k.st(` stands only for
  a local and a global array, lines 1088, 1134, 1349). No test under `tests/` reaches either branch.
- What happens today: no C source can state the alias that would let `f__wf` prove a framing row through either (address-of and array decay are refused in a contract:
  my `e16`-`e18`, `s01`-`s10`), so the two branches only add disjuncts to a method's `?:` chain and to a row that then fails on its other disjuncts. Fail closed; by reading,
  each disjunct is right (the slot test is on the element slot, the type test is static, the atom holds every leaf of the part).
- What should be: a self-test pair for each (if the checker admits a VIR that states the alias), or the branches leave until a part reaches them, or the record's "As built"
  for Commit 2 names them as built and unpinned, with the reason.

### NOTES

**2. Fact (d) of a leaf over a range atom is pinned by the self-test only** (`fqm_keep_leaf`, `fqm_keep_other_leaf_fail`, `fqm_keep_owned_fail`; no base offset). `tests/`
holds the cell form alone (`keep_y`, `keep_x_only` in `forall_struct_facts*.c`). The interval with an offset is the same code line as a scalar element's
(`lower.cpp` (d), `lo_raw(p, k)`), which older tests pin. Programs that could be added as they are: `p/m11` (verifies), `p/m12`, `p/e02` (`reads(p[1])` beside an owned alias:
the fact is written over `[offset_of(p) + 1, +1)`, read in `out/e02*.vpr`), `p/e05`, `p/i01`, `p/i02`.

**3. A guard that reads a member the binder does not index** (`!(0 <= i && i < h->top) || p[i].x > 0`: the stack of the record's Context) is reachable in F1a and has no
test. It behaves: `p/z02` (the count grows, the `ensures` divides: `division-by-zero` at the `ensures`), `p/z10` (a caller with a bad item below `top`: `precondition`),
`p/z01`, `p/z05`, `p/z06` fail at their rows; `p/z03`, `p/z04` (`cerastes_old(h->top)`), `p/z11` verify. Worth a pair.

**4. The retired `expect:` row** of `tests/memory/negative/forall_reject_member_array_code.c` (L52) is the plan's F-1 (`.claude/plans/m4-5e3-...md` line 158). Reproduced: f1
prints the two other rows only; the session's rejection lists of base and f1 differ by F-1's two rows and the 30 rows of the new tests, nothing else.

**5. Older rules met on the way, none of this part:** an enumeration leaf's fact (a) is the range of its enumerators (`0 <= g(s) <= 1` in `out/n09*.vpr`); the frozen base
does the same for an array of enumerations (`p/x01` verifies on `S/frozen/base`). `p[i].next == p` (the pointer argument as a value in a contract) and a function-pointer
leaf compared with `NULL` (no fact (a)) are accepted, as 0061 has them for elements; neither is pinned for a member. `p/y01` (`forall(le2, p, p + 1, n - 1)`, then
`p[0].x <= p[2].x`) is a false alarm: two instances are needed and no term stands at the middle slot.

**6. The record has no "As built" entry for Commit 2 yet** (the diff of the record is item 11 (3)'s rewording): owed at the commit, with what item 1 above decides.

## What I tried to break, and what happened (briefing's points)

1. **Ghosts and the scalar tie.** Two leaves (`a08`, `a09`, `a15`-`a17`, `t03`, `t04`), two roots (`a05`), two states (`a18`-`a21`, `c03`, `w06`, `w07`), two types (`a01`-`a04`,
   `u10`: refused, `forall_argument_mismatch`, also a `typedef` with other qualifiers), an offset argument (`a06`, `m06`, `m07`), `p->x` against another slot (`a07`), a by-value
   parameter (`e01`), `g[e].x` (`a12`), `p[1].a[e]` and `p->a[1]` (`a13`, `a14`), the result (`t01`), a load (`t02`, `s14`), two sites of one function with other arguments
   (`m01`-`m05`: no stale substitution). Each wrong contract fails with `division-by-zero` at its own clause. Ghost names read in the Viper: `_m0`, `_m1`, `_m0_m0`, `_m1_m0`.
2. **Facts (c), (d).** (c) across two leaves (`c01`), with an offset alias (`c02`), across states (`c03`); (d) from `reads(p->x)` for `y` beside an owned alias (`e07`), from
   `reads(p[1])` and `reads(*(p + 1))` beside an owned alias of slot 0 (`e02`, `e03`), a range of one beside an owned neighbour (`e05`, `e06`), no partner (`e09`), a guarded
   atom (`m14`, `m15`: the fact carries both guards, read in the Viper), two cells (`e08`), a nested cell atom (`d07`). All fail at the `ensures`. One parameter cannot hold a
   `reads` and an `owns` atom or a range and a cell atom (refused), so an interval other than the atom's needs a second formal: tried, fails.
3. **Framing.** Another leaf (`e10`, `y06`), another block (`e12`), past the interval (`e13`, `e14`, `e15`, `q06`, `s12`, `y03`), a block atom (`s11`-`s13`), a loaded atom
   (`s14`, `s15`), a marked site and a pre-state read through an alias (`m08`), a marked alias in the post-state (`i04`): `permission` each time, or the right row.
4. **Trigger sets.** A script over the 253 Viper programs my probes emitted (both modes): every trigger set of a user quantifier names exactly its clause's binders. Vacuity: `assert false` planted at
   the end of every method of 6 emitted programs (22 methods, `f__wf` with facts (b), (c), (d), guards, two classes, a loaded alias): 22 reported.
5. **Walkers and shapes.** 40 shapes of read (`r01`-`r40`): another index form, pointer arithmetic, `&p[i]`, a load in the chain, an element of an array member, a decayed
   array member, a second index, a conversion round the index: refused, each by name. An index that reads memory, inside and outside the function (`h05`-`h07`, `z08`, `z09`):
   refused. A read the binder does not index under an offset argument (`h01`-`h04`): refused. Two classes with a guard or arithmetic over members (`k14`-`k17`): refused.
6. **Marked rule, `old`, unindexed reads.** `must_init` and `ref_to_uninit` by root, at `p + 1` and through `p->x`, `p[1].x` (`e19`-`e23`): refused. `old` dropped or on the
   other leaf (`g17`, `g18`, `w01`, `w03`), `p[k].x` and `p->x` at another slot or state (`a21`-`a23`): fail.
7. **Calls.** `a + 1`, `&a[1]`, `a + k`, a global array, a member array `w.a`, `&s` of one structure as the actual; a caller that reads the slot below the argument, another
   leaf, or passes one bad element; an unindexed `p->x` and `p[r].x` of the callee at an offset actual; a class at `i - 1` (`g01`-`g16`, `k18`-`k20`, `j01`-`j08`, `q04`,
   `q05`): every wrong caller fails at its `precondition` or `postcondition`, every control verifies.
8. **What stays shut.** A loop invariant and a `check`, also for a member the binder does not index beside a scalar class (`k10`, `k11`); a `pure` function's contract
   (`k01`); predicates (`k02`, `q07`, `s16`); `cerastes_unfolding` round a quantifier (`v01`-`v03`); a global array, a member array, a loaded pointer, the result as the
   argument (`k05`-`k08`, `n02`); an argument that reads memory (`n13`, `n14`); `!forall` (`n17`); a nested quantifier (`n15`). A lemma is framed as an ordinary function and its
   wrong contract fails (`k03`, `k04`). C++: a base class, a static or reference member, a class template: refused (`u01`-`u06`). A `const` array of structures as a call's actual: refused as a type (`b01`-`b03`).
- **C against C++20:** 101 of the probes run in both modes: 0 verdicts differ (`cppsweep.log`).

## Claims reproduced

- The 27 new C tests and doc examples in C mode and all 29 (with the two `.cpp`) in C++20 mode: every `expect:` row met on the frozen f1 binary (my own comparer, `expect.py`).
- The VIR self-test on the frozen binary: 5743 lowering cases, 1811 rejection cases, 0 problems (the floors `scripts/check.sh` now states).
- 18 of the 52 `fqm_*` self-test files through the pinned Silicon: each verified or failed at exactly its expected line (the ties, (c), (d), the cell, block and type sites).
- `S/mutator-ts-report-1.md`: 6 fixtures rerun (`p64_wf`, `p64_wf_fail`, `ghost1_shared_evidence`, `ghost2_other_fail`, `slot1_wrong_evidence`, `slot1_right_fail`): the same
  verdicts, the two evidence files verify as the report says they do.
- Old text unchanged: the session's two regenerations (`S/base/vpr`, `S/f1/vpr`) compared byte for byte by me: 17,908 common files, 0 differ; 48 new, all `forall_struct*`.
- No `inhale`, `assume`, axiom or predicate is added by the diff of `src/`; the new ghost functions stand in the tagged `Hvq_` domain.

## Not reproduced, not covered

- The lints and their tests (not in the snapshot: Audit TL), the mutation lane, the full check, the raw rejection texts, the docs build, the `native-ok` rows.
- The other 34 `fqm_*` files on Silicon; the other T-S fixtures; il-analyst-v's slow failing check with 8 members.
- Hand-built VIR: I could not add a self-test case without a build, so the two branches of issue 1 and every form the encoder refuses first were judged by reading only.
- `--strict-init`, `--strict-owner`, the long tier; parts F1b, A2, F2, F3, A1 (not in this snapshot beyond their refusals).
- Timings: the machine's load average was 55 to 65 in the second half; my run times (7 to 50 s) say nothing about the tool.

## The 34 programs that verified

Controls: `g04`, `g06`, `g13`, `g16`, `i02`, `j01`, `j05`, `j08`, `k13`, `k20`, `m03`, `m05`, `m07`, `m11`, `q03`, `q05`, `q09`, `s13`, `t05`, `w02`, `y05`, `z03`, `z04`, `z11`.
Well-formed contracts that claim nothing false: `n09` (note 5), `r17`, `r18`, `r23`, `r24`, `r25`, `r33`, `r35`, `r36`, `w05`.
