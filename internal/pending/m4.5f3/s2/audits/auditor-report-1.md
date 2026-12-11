# Audit B, report 1 (M4.5f3 session 2): Part B, sequences over predicates

Snapshot `B` = `4d9b1be781e9` against `7deedf9e`. Binaries: the audit worktree's, sha256 `667d7aa9d59b` (cerastes) and
`8d9536c69f05` (cerastes-fe), the same as `build/m4.5f3/s2/frozen/b1` [R: sha256sum]. Probes and their outputs:
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s2/audit-b/` (called `AB/` below).
[R] = read or run by me (file:line or the probe); [I] = inferred.

## Verdict

- **Blocking: none.** No wrong program verified. 78 full runs through Silicon (c23 and c++20): 18 `verified`, all of
  them correct programs; 53 exit 1 with the expected errors; 7 exit 3 (issue 2 and note 1) [R: `AB/a*/*.ver`].
  The diff adds no `inhale`, `assume` or axiom in `src/`, and none stands in the 4490 `.vpr` files my runs wrote [R: grep].
- **Should fix: 5** (1 is the one already being fixed; 2 to 5 are new to this report, all fail closed).
- **Notes: 8.**

## The attacks

1. **A getter's implied `ensures`: HELD.** The `ensures sq_in(result, lo, hi)` line is written for every function whose
   result is a sequence, from the same type as fact (i) (`src/vir/lower.cpp:33514-33529` and `:33838`) [R]. Silicon proves
   it or the run fails: `long`, `unsigned`, `unsigned long long` and `signed char` payloads, an `int` payload into
   `cerastes_seq(char)`, a narrowing cast `(int)n->value` and `n->value + 1` each give the conversion or overflow row
   plus `postcondition: the sequence "node_values" returns may hold a value outside the range of T`, both modes where
   run (`AB/a1/a1_{long,unsigned,ullong,uchar_from_schar,char_from_int,long_cast,arith}.c`); `int`, `char` and `bool`
   payloads verify (`a1_ok_int`, `a1_char_ok`, `a1_bool_pay`); an `int` payload in `cerastes_seq(long)` passes its
   getter, and my `INT` claim over it is then unprovable, as it should be (`a1_long_from_int`) [R]. An enumeration payload is refused (`AB/a9/e1`), a
   scalar pointee and two leaves under `?:` get their rows (`AB/a9/e2`, `e3`: emitted text read, not run) [R/I].
   The base case missing: `null-dereference` (`AB/a7/g4`). A getter with no body, over a predicate with no body, or applied
   to `n` itself: refused (`AB/a7/g1`, `g2`, `g3`). A self-applying getter written without `decreases` still gets
   `decreases P_nodes(p)` (`AB/a7/g5...vpr:80`) [R]. Vacuity: with the contradictory clause
   `cerastes_seq_len(node_values(n->next)) < 0`, `CERASTES_CHECK(0)` fails, a `fold` of a real node fails (`fold`), and a
   false `ensures` over the getter fails, both modes (`AB/a4/v1_contra.c`) [R]. Fact (i) in `__wf`: only
   `sq_in(<hva_ ghost>, lo, hi)`, tied to the callee's own `ensures`; the direct form `cerastes_unfolding(P(a), E)` with a
   sequence value is refused in both modes (`AB/a2/d1` to `d4`), so no synthesized getter of type `Seq[Int]` exists [R].
   The value clauses assumed in `pg_...__wf` are the same expressions as the predicate's body and the `fold` row
   (`AB/a4/c_len_ok.c.c23.vpr:73,110,133`, `c_eq_empty...:73,110,133`) [R].
2. **Entry values: HELD.** `old_value_node` writes `old(...)` with no label in every mode, over the formals
   (`src/vir/lower.cpp:9988-10008`); `old[lh_k]` is written only by the array loops (`:27387-27507`), never around a
   getter [R]. Must-fail probes, each failing where it should: a write then "unchanged" (`AB/a2/o1`), two pushes claimed
   as one (`o2`), a write before the loop (`o3`, `invariant-entry`), a write inside the loop (`o3b`, `invariant-preserved`),
   the list relinked and a node freed before the loop (`o8`), a pop claimed wrongly (`o6`), parameters swapped in the body
   (`o5`: the `ensures` reads the entry values), `_at` over an entry value with no bound (`o7`, `out-of-bounds`). The correct
   twins verify (`o1b`, `o2b`, `o3c`). An entry value with no instance at entry: in an `ensures` the `__wf` framing row fails
   (`permission: the contract of "mk" calls stack_values(t) without holding stack(t)`, `o4`, both modes); with `t == s`
   required it is read and a wrong claim fails (`o4c`); in a loop invariant it is refused (`o4b`); over a parameter the
   function assigns, refused (`o5b`); in a `decreases`, refused (`AB/a5/m4`, `m7_fn_old`) [R].
3. **Item 10: HELD for soundness; BROKEN at the back edge by a false `leak` (issue 1, known).** By case [R: `AB/a3/`]:
   both null, two held, entry only: verified (`p4c`); both null, one held: counted row at the entry (`p2`) and at the back
   edge (`p5`); equal and not null: pair row at the entry (`p3`) and at the back edge (`p6`); one null and one not, either
   order: verified (`p4a`, `p4b`, and `AB/a8/p14` with a `for` and `continue`); vacuity: `CHECK(0)` in the body and after
   the loop fail (`p9`, `p9b`); a stray `fold nodes(NULL)` in the body (`p8a`, `p8c`), before the loop (`p8b`), a third
   null instance (`p12`) and one of two never unfolded (`p11`): each `leak`; a wrong value claim over the pair (`p13`):
   `invariant-entry`. No exit 3 in any case. Limits [R: emitted text, `AB/a7/t1` to `t5`]: two predicates, a predicate that
   is not nullable and three instances keep the strict row, no `2 * write`; `nodes(a) && items(c) && nodes(b)` counts the
   `nodes` pair and keeps the two strict cross rows; two `CERASTES_INVARIANT` clauses make one counted pair (`t5`); a `do ... while` is refused (`AB/a8/p15`); a return keeps
   the strict row (`t4`, run) and so does a call by the code (both new branches are under `at_loop`,
   `src/vir/lower.cpp:10351-10440`). No fold is inserted. Byte identity of
   the rest: regenerated with the frozen binary, the 11 programs that hold a loop pair row give 44 files, 16 different
   (the 4 F3 programs x 2 modes x `.vpr`/`.map`) and 28 identical to `base/vpr` [R: `AB/regen`].
4. **The value clause: HELD (fail closed), with a reader/checker disagreement (issue 3).** Accepted and emitted
   [R: `AB/a4/c_*.c`, both modes for most]: `len < INT_MAX`, `< 5000000000`, `< 18446744073709551615ULL`, `< 'a'`,
   `< sizeof(struct node)`, `< 0`, `g(p->m) != cerastes_seq_empty(int)`, `g(p->m) != g(p->m)`. Refused: `_at`, a length
   plus one, a length of a `_concat`, a length against a getter or an enumerator or `(1 == 1)`, `< -1`, `!= -1LL`,
   `(int)len < 5`, `!(len < 5)`, a getter over `n` instead of `n->next`, `_of(int, 5000000000)`, `_of(char, 300)`,
   `_of(unsigned, -1)`, `(char)300`, `?:`; a mixed `_concat` and `cerastes_seq_empty(char)` against an `int` sequence are
   EDG errors. No constant outside its type reaches a clause.
5. **Measures: HELD.** `decreases sq_len(G ? pg(v) : sq_empty())` on the loop and the method
   (`AB/a5/m1_loop_ok...vpr:116`, `m2_fn_ok...vpr:105`); non-descending twins fail with `termination`: a loop that only
   writes, a loop that grows the list, a function that calls itself on `n`, both modes (`m1_loop_nodescend`,
   `m1_loop_grow`, `m2_fn_nodescend`) [R]. Refused [R]: the length over a variable with no instance in the invariant or
   the `requires` (`m3`, `m7_fn_other_param`), of an entry value (`m4`), in arithmetic, under a cast, a comparison or a
   `?:` (`m5_*`, `m7_fn_plus`), of a `_drop`, a `_concat` or a `pure` function of the getter (`m6_*`), a bare sequence
   (`m6_bare_getter`), a function measure over a parameter the function assigns (`AB/a8/m10`). A recursive call with the
   instance open fails at the mapped held row, no exit 3 (`AB/a8/m9`).
6. **The lint: no unsound admission found; it refuses the encoder's real output (issue 4).** 61 lint runs over hand
   mutations (4 of them identity controls) of
   `scripts/testdata/predicates/{pred_loop_pair,seqb_getters_alone,seqb_old_value_ensures,seqb_len_measure_function}.vpr`
   through B's lint [R: `AB/a6/mut.py`, `mut.log`]. Refused: every weakened counted row (`none`, arms swapped, `3 *`,
   `!=`), the counted row at a function's end or in the other order, an extra, a null, a duplicate or an `x == x` term in a
   leak row's exemption, `acc(P(b), 2 * write)`, a dropped `<= write` row, a dropped or second `ensures` on a `Seq[Int]`
   getter, a narrower or other range in the `ensures` or in fact (i), any other fact over an `hva_` ghost, an axiom in a ghost
   domain, `|s|`, `++`, a slice, an index, `Seq(1)`, `x in s`, `old[label]`, `inhale`, `assume`, `decreases *`/`_`, a
   measure with arithmetic, another default or a `true` guard. Accepted, none of them unsound: see notes 4 and 5.

## Issues

1. **should fix (known; the fix is being built): the back-edge leak rows ignore the counted pair.**
   `src/vir/lower.cpp:22518` (`predicate_leak_rows`) still writes `perm(P(x)) <= write` for each instance, so two null
   instances carried by the loop are a false `leak` [R: `AB/a3/p10_two_nulls_backedge.c`, run before the coordinator's
   note]. Fail closed. For the re-read of the fix: (a) B's lint knows the bound only as `<= write`
   (`scripts/lint_viper.py:5031`), so the amended row needs its own rule, positive identification: the back-edge run only,
   the counted pair only, both instances, the invariant's order [R]. (b) [I] `tests/memory/negative/pred_loop_pair_back_edge.c`
   will probably keep two `permission` errors at L76 after the fix, not one: inhaling `(a != null) ==> acc(...)` splits the
   path, the pair row fails where `a` is not null and the counted row where `a` is null and the old `c` is not. Its
   `expect:` line is the owner's (invariant 1).
2. **should fix (new): a correct getter ends in exit 3.** Under a nullable predicate the nested application of a
   sequence getter is written `(p != null) ? pg(link) : sq_empty()`. The default is a function application on a dead
   path; Silicon prints "Could not resolve expression sq_empty() ... during the axiomatisation of function pg_..." and
   the driver accepts that line for `pf_` names only (`src/driver/silicon_output.cpp:204`). Silicon's own verdict is
   "verified" (exit status 0); cerastes exits 3. Reproduced in both modes [R]:
   `AB/a8/l2b_len_getter_arith_bounded_ok.c` (an `int` getter `1 + (int)cerastes_seq_len(node_values(n->next))` with the
   predicate's bound; `...c23.vpr:91`), `AB/a8/w1_seq_getter_no_live_empty.c` (a sequence getter whose base case is
   `cerastes_seq_of(int, 0)`), and beside true errors `AB/a8/l2`, `l3`. `node_values` itself escapes only because its
   null branch holds a live `sq_empty()` that Silicon resolves the dead one to [I, from record 0062 item 11's trace].
   So: every getter under a nullable predicate that applies a sequence getter to its link and has no other live
   `sq_empty()`. No wrong verdict; an internal error with no C line on a program inside Part B's surface.
   Not determined: whether the warning may be accepted for a `pg_` function (record 0069 item 8 says 0062 item 11's
   argument excludes `unfolding`); what would settle it is that trace in the pinned Silicon, or a default that is no
   function application.
3. **should fix (new): reader, checker and record disagree on `_of` and `_concat` in a value clause.** Record 0074
   item 3 admits `==`/`!=` of sequence expressions without `_at`, `_take`, `_drop`. The reader accepts
   `cerastes_seq_of(T, c)` of constants and `_concat` (`src/backend/encode.cpp:10250`, `clause_seq_ok`) and names them as
   allowed in its refusal texts; the checker and the lowering have no case for `SeqOne` or `SeqCat`
   (`src/vir/check.cpp:1645-1766`, `src/vir/lower.cpp:9580-9613`). Result [R: `AB/a4/c_of_int5.c`, `c_concat_ok.c`,
   `c_len_of_concat.c`, both modes]: exit 2 from the checker's backstop, tag `unsupported_expression` (decision 0012),
   at the clause's line, with the text "has an operand that is not an integer constant or an application of a getter",
   or "applies no getter" for a clause that does apply one. Fail closed. The two pins written after the snapshot,
   `tests/memory/negative/pred_seq_reject_clause_concat.c` and `pred_seq_reject_clause_unequal_of.c`, mismatch in
   4 runs for this reason (expected `cerastes-sequence @ L28`, got `cerastes-unsupported_expression @ L30`)
   [R: `AB/rejections-b.log`]. Either the lowering is built for the two forms or the reader refuses them with
   `sequence` and the record says so. (Since the snapshot the second was done: see "After the snapshot".)
4. **should fix (in progress, lint-owner): B's lint refuses all real Part B output.** Each of 8 emitted programs I
   gave it is refused, and all 8 verify (7 by my runs; `rev.c` is the tree's `pred_seq_stack_reverse.c`, PASS in run 1) [R: `AB/a6/rev.c.c23.vpr` 5 problems, `AB/a6/real/*.vpr`]: (a) the value of a
   `Seq[Int]` getter must match one fixed text (`scripts/lint_viper.py:8008`) built from the self-test's shape
   `(x == null) ? ...`; the reader writes `(((x == null) ? 1 : 0) != 0) ? ...`, and any other value (`_take`, two leaves,
   a conversion) has no shape at all; (b) a value clause `sq_len(pg(link)) < N` or `pg(link) != sq_empty()` is no clause to
   the predicate rule, with three follow-on refusals (the `fold` row, the getter's leaves, the `__wf` assumption);
   (c) an application that is an argument (`sq_in(G ? pg(a) : sq_empty(), lo, hi)`, inside `sq_cat`) fails the "default,
   then `)`" rule; (d) the `__wf` framing row of the contract's guarded application is not recognised (`rev.c.c23.vpr:111`). Item 10's rows pass on real output,
   `continue` included (`AB/a6/real/p14_for_continue.c.vpr`, `p4a_null_nonnull_ok.c.vpr`: the getter's shape is their
   only problem). Fail closed; `scripts/check.sh` cannot be green at B.
5. **should fix: invariant 2 at the snapshot.** In B's tree several rules have their must-fail test only as a draft
   or as a self-test case that failed in the first run: the getter's implied `ensures` (C twin
   `pred_seq_getter_char_narrowing.c`: draft), the `fold` row of a length clause (drafts; `seqb_push_no_length_bound_fails.vpr`
   passes), the measures (drafts; `seqb_len_measure_function_not_descending_fails.vpr` failed for another reason), the
   refusals S-B1 to S-B4 (drafts at B; in `tests/` since, 4 runs mismatching, issue 3) [R: `git diff --stat`, `run1.out`].
   My probes above are usable as twins for the rows that have none.

## Notes

1. `AB/a4/v2_contra_eq.c` (the contradictory clause `g(p->m) != g(p->m)`): exit 3 by the same warning as issue 2, on a
   leaf read. The class is older than Part B (0069 item 8); fail closed [R].
2. Two refusals come from the checker's backstop with a general text, not from the reader: a function measure over
   a parameter the function assigns (`AB/a8/m10`) and a bare sequence as a measure (`AB/a5/m6_bare_getter`) [R].
3. il-analyst report 2 says 31 new lowering cases; the self-test has 21 (4382 - 4361) and 11 rejection cases [R].
4. The lint does not require the held, pair or counted rows to be present (mutations M1, M3; M5 replaces the pair
   row by a tautology). The base lint is the same on the base's Viper (5 deletions, all clean), so nothing was weakened;
   Silicon's own exhale then fails, exit 3 [R: `AB/a6/base/bmut.py`].
5. The lint accepts fact (i) over a ghost at another argument (`hva_...(null)`, G10), a `false` guard (T13, by its
   rule), an `ensures` with its `old(...)` dropped (O4) and a pure sequence conjunct in a method's `requires` (O5).
   Harmless or outside what a lint can know: a range of an uninterpreted function; the framing row fails for a false
   guard; O4 and O5 are texts a C contract can produce [R].
6. `cerastes_seq_len(g(p->m)) < -1U` is refused though `4294967295` is a `size_t` (`AB/a4/c_len_m1u`): a false refusal.
   `(unsigned long long)cerastes_seq_len(g(p->m)) < 5ULL` is accepted as the exact length (`c_len_cast_ull`): the same
   mathematical clause, but a conversion item 6 names [R].
7. EDG prints warning #550-D ("set but never used") for a pointer named only in annotations, and #186-D for
   `len < 0`; two of the test-mutator's files failed on the first in run 1 [R].
8. My rerun of `scripts/rejections.py` (4 front-end processes, 2 minutes, no Silicon), 7 serial lint runs and 5
   regenerations through the hook overlapped the `run_tests.py` runs that began at about 02:29 UTC: my gate printed
   the count but did not stop the first of them. Every Silicon run of mine ended by 02:27:01 UTC, with no runner active.

## Reproduced, and not

- **Reproduced [R]:** the frozen binaries are b1's; the VIR self-test (4382 lowering and 1086 rejection cases, 0
  problems; the 4361 old outputs byte-identical to `base/selftest`, the whole identical to `b1/selftest`); the rejection
  corpus with b1's binaries over today's tree (every line of every test that existed at the base identical to
  `base/rejections.txt`, 5489 lines; 28 lines added by 14 new `pred_seq_reject_*` tests); the regeneration for the 11
  pair-row programs; the first run's false `leak`; no inserted fold; no `inhale`, `assume` or axiom added; the plan names F3's retirement of
  `pred_loop_pair_two_nulls.c` (`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md:121`).
- **Read, not rerun:** the three whole functions and their twins (`build/m4.5f3/s2/test-mutator/run1.out`: PASS in both
  modes); S60's fixtures.
- **Not reproduced:** the full regeneration (10,164 identical, 10 different); the raw rejection texts (`rejtexts.py`);
  the lint's own mutation battery and `scripts/test_lint_viper.py`.
- **Not read:** `lint-owner-report-1.md`, `test-mutator/part-b-tests.md`, the drafts (beyond a grep), the code of `b2` (the fix: only its emitted text, below).

## After the snapshot (the fix build `frozen/b2`, emitted text only, no Silicon run; not audited)

Five of my probes through b2's `cerastes` with the regeneration hook [R: `AB/b2/`]:
- Issue 1: the back-edge rows are now `perm(P(a)) <= ((a == b) ? (2 * write) : write)` for both instances
  (`AB/b2/p10_two_nulls_backedge.c.c23.vpr:149-151`); three instances keep `<= write` and no `2 * write`
  (`AB/b2/t3_three.c.c23.vpr:86-88`). By cases the bound still reports a third null instance, a stray one beside a null
  `a`, and one outside `{a, b}` [I]; the Silicon twins for the re-read are `AB/a3/p5`, `p8a`, `p8c`, `p10`, `p11`, `p12`.
- Issue 3: b2's reader refuses `_of` and `_concat` in a clause with `sequence` at the predicate's line
  (`AB/b2/c_of_int5.c.c23.out`, `c_concat_ok.c.c23.out`), and the live record's item 3 is narrowed to match.
- Issue 2 is untouched: the default is still `sq_empty()` (`AB/b2/w1_seq_getter_no_live_empty.c.c23.vpr:83`), and
  the session's second run holds no "Could not resolve" line (`build/m4.5f3/s2/test-mutator/run2.out`), so no test of the
  tree meets it yet [R: text; I: the exit 3 on b2].

## Addendum 1 (after the coordinator's second fact: item 10's pair as ONE assertion)

The amended row is `((a != b) || (a == null)) && (perm(P(b)) >= ((a == b) ? (2 * write) : write))`. The conditions are
those of the two rows, so the case table of attack 3 stands: `p2` and `p5` fail the counted condition, `p3` and `p6` the
pair condition, the rest hold; only the two texts in my `.ver` files become one.

- Issue 1 (b) is confirmed by the session's second run (the coordinator's fact, not a run of mine). **My mechanism was
  wrong:** it is not a path split. cerastes runs Silicon with `--numberOfErrorsToReport 0` (`src/driver/silicon.cpp:84`),
  and Silicon goes on after a failed assertion with that assertion assumed [R: the probe below].
- **Measured on the one-assertion form** (hand-made `AB/one/one_row.vpr`, the pinned Silicon, cerastes's options, one run
  with no runner active; `AB/one/one_row.out`) [R]:
  - `b` aliases `a`, `a` may or may not be null, one instance held: **two raw errors at the one Viper line**, one per
    conjunct (Silicon splits the conjunction and goes on after the first);
  - equal and not null: one error, the first conjunct; both null and one held: one error, the second conjunct;
    distinct and the later one not held: one error, the second conjunct;
  - both null and two held: holds, the amended leak bounds hold, and a third instance exceeds the bound.
- **For the re-read:**
  1. C level: both raw errors are `assert.failed` / `assertion.false` at one line, so they map to one entry, and the
     driver removes a repeated rendered error (`src/driver/report.cpp:212-223`) [R: code]. One `permission` is what
     `pred_loop_pair_back_edge.c` should give [I: not run on the new build].
  2. A `.vpr` twin run directly through Silicon (the self-test's `seqb_pair_alias_*`) will see two raw errors at one
     line; its `expect:` lines must fit that [I].
  3. After a failed row the rest of the path is checked under the row's assumption: `assert false` right after the row is
     silent in `alias_unknown` (line 15) [R]. No verdict is affected (the method has its error), but a vacuity twin must
     stand on a state where the row holds, as `p9` and `p9b` do.
  4. The lint: B identifies the two-row form (`scripts/lint_viper.py:5023`, `:7272`). The new rule should replace it,
     refuse the old counted row, and pin both conjuncts. In the two-row form the pair row was a plain `assert` the lint
     did not identify, and my M5 weakened it to a tautology unnoticed (note 4); one assertion lets the lint close that.
     For its battery: M4, M4b, M4c, M4d, M5, M6, M14 of `AB/a6/mut.py`, and three more: the first conjunct dropped, `&&`
     made `||`, `(a == null)` made `(b == null)`.
  5. The one text must read true in three failing states: equal and not null; both null with fewer than two held;
     distinct with `P(b)` simply not held (`tests/memory/negative/pred_loop_back_edge_two_chunks_dropped.c`).

Nothing of mine is running. I wrote only under `AB/` and this file.
