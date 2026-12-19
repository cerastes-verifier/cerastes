# Audit G report 1 (M4.6 session 7): the lint's grouping hole (question 654)

Auditor: soundness-auditor, read-only. Start 13:08:20Z, report written 13:39Z (31 of the 45 minutes).
Snapshot audited: `refs/tmp/m4.6-s7-g` = db0288ed (worktree `build/m4.6/s7/audit-g-wt`), against the tip 506c145d
(`build/m4.6/s7/base-wt`). W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, S = W/build/m4.6/s7,
H = /tmp/claude-1000/s/069860729182/scratchpad/h (my scripts, logs and mutated copies; nothing was written into the
repository; every mutant was built in memory or under H). Every run single-threaded, `CERASTES_JOBS=1`, no
`run_tests.py`, no advisor. The lint's token stage (JVM) ran only in the two CLI confirmations named below; every other
run called `lint_vpr` in process (the rules, no token stage).

## Verdict: BLOCKING, 1 item (B1). It blocks the claim "closed", not the code.

The diff is a strict tightening in everything I ran: I found no text the tip refuses and this lint accepts, the four
families of the briefing are closed against the regroupings I wrote by hand, and no real file of my sample is refused.
What does not hold is the implementer's headline ("closed ... for every family the new probe reaches, 6292 grouping
mutants, 0 accepted"): that count is over `scripts/testdata` only. On real encoder output the implementer's own class
`tg-trusted-other` still has accepted mutants, one of them a wrong assumption in a trusted `ensures`, in the very row
the guard's written-text alternatives were added for (question 3 of the briefing: yes, they can).

The scope the owner's answer 654 names (the 373 `clause-regrouped` mutants of the three families) holds on my
one-per-file sample: 0 of 198 clean, the tip 25, 0 regressions.

If the orchestrator lands the change as it is (it is never looser than the tip), B1 has to go into the record as an open
hole with the claim narrowed; it is not a regression (the tip accepts the same texts).

## Blocking

### B1. Declared functions' contracts (site 7, `lint_grouping_forms`): the implementer's own rotation class has accepted mutants on real output; one makes "the result is never null" a trusted postcondition

File:line of the rule: `scripts/lint_viper.py:16176` to `16228` in the snapshot (`GROUPING_FORMS` 16176,
`GUARD_WRITTEN_RE` 16196, `grouping_form_problem` 16199, `lint_grouping_forms` 16216); the guard entry and its three
written alternatives from 16180.

(a) The row the alternatives were added for. `S/base/vpr/tests/memory/struct_array_owner_partnerless.c.c++20.vpr:82`
(bodiless `f_mk__1`, "trusted-contract declared here"), as the emitter writes it:

    ensures ((!(res == null)) && ((res != null) && (offset_of(res) < len(block_of(res))))) ==> (len(member(res, 0)) == 4)

rotated (full parentheses, the tg class's own shape, "a node rotated, `&&` over `==>` (left)"):

    ensures (!(res == null)) && (((res != null) && (offset_of(res) < len(block_of(res)))) ==> (len(member(res, 0)) == 4))

The second text states `!(res == null)` of every result: a caller's `if (p == NULL) { ... }` after the call is dead
code. Accepted by the new lint and by the tip. Why site 7 passes it: the guard's token occurs once, and written
alternative 1 matches the inner `((res!=null)&&(offset_of(res)<len(block_of(res))))==>` once; the count cannot tell
"guard behind a null test" from "null test beside a guarded row". The C23 spelling (line 82 of `...c23.vpr`,
`!(((res == null) ? 1 : 0) != 0)`) behaves the same. Line 83 too, and the same rows of the sibling `struct_array_owner_partnerless*` files (6 such mutants accepted in the
sample of (b)). `python3 -B H/probe.py S/audit-g-wt/scripts` shows the pass alone on both texts (rows 7 and 7r: both
accepted).
Commands (both print the acceptance):
- the complete lint, rules and token stage: `cd S/audit-g-wt && CERASTES_JOBS=1 python3 -B scripts/lint_viper.py
  H/m/p_orig.vpr H/m/p82rot.vpr H/m/q82rot.vpr` -> `lint_viper: 3 files clean` (p_orig is the file unchanged, p82rot
  and q82rot the C++20 and C23 rotations; each has its `.map` beside it);
- the implementer's generator on the file: `python3 -B H/tgone.py S/audit-g-wt/scripts
  S/base/vpr/tests/memory/struct_array_owner_partnerless.c.c++20.vpr` -> `tg mutants 17 accepted 2` (lines 82, 83).
The four `struct_array_owner_partnerless*.vpr` files are not in `scripts/testdata`, so the 6292-mutant run never made
this mutant.

(b) The same class over a sample of real declared-function files. 32 files of `S/base/vpr` that hold a
"trusted-contract declared here" method (every 23rd, plus the four partnerless files; list `H/decl.list`):
- `lint_mutate.py --new S/audit-g-wt --classes tg-trusted-other --scope trusted --max-per-class 8 --seed 5 --jobs 1
  <the 32 files>`: 171 mutants, 18 clean under the new lint (`H/repro-tg-real.log`);
- in process, up to 30 rotations per file (`H/tgmany.py`, log `H/tgmany-new.log`): 315 mutants, 44 accepted by the new
  lint; the tip's lint on the same 315 accepts 246 (`H/tgmanyb.py`; per kind of rotation the new count is at most the
  tip's: counts, not compared mutant by mutant). The 44: 6 are (a); 38 are rotations inside composite clauses that hold the
  encoder's expansion of `owns` under a path condition. Two examples, both accepted
  (`python3 -B H/show.py S/audit-g-wt/scripts S`):
  - `S/base/vpr/tests/memory/negative/block_path_weaker_requires.c.c++20.vpr:34` (`f_lend__0`, a `requires`):
    `... && acc(p_p__0.v_int)) && acc(p_p__0.d_int)) && (p_p__0.d_int ==> (((-2147483648) <= p_p__0.v_int) && (p_p__0.v_int <= 2147483647)))`
    as `... && acc(p_p__0.v_int)) && acc(p_p__0.d_int)) && p_p__0.d_int) ==> (((-2147483648) <= ...` (the block's
    permissions become the antecedent of the range: the caller no longer has to give them), and
    `(p_p__0.d_int ==> (((-2147483648) <= p_p__0.v_int) && (p_p__0.v_int <= 2147483647)))` as
    `((p_p__0.d_int ==> ((-2147483648) <= p_p__0.v_int)) && (p_p__0.v_int <= 2147483647))` (the upper bound outside
    the flag: the fourth family's hole, here for a one-cell atom of a declared function's contract);
  - `S/base/vpr/tests/memory/negative/pure_keep_fact_cell_owns_alias.c.c++20.vpr:126` (`f_keep_cell_alias__2`, an
    `ensures`): the liveness permission `acc(lvloc(block_of(p_a__0)).lv, amt_0)` moved out of its path condition
    `(!(p_c__2 == 0)) ==> (...)`.
I did not determine, for each of the 38, whether the rotated node is the encoder's expansion or the user's own
operator (the report's section 6 excludes the user's text); the two printed above are the encoder's expansion.

What would close it (for the lint-owner, not checked): read each clause with `canon_viper`'s tree instead of counting
texts, or at least count the composite `!x==null&&x!=null&&offset_of(x)<len(block_of(x))==>` as a form of its own
against alternatives 2 and 3, and probe with the tg classes over `S/base/vpr` and `S/base/st`, not only testdata.

## The four questions

1. Never looser: nothing found. PASS as far as tested.
   - The reader (`lint_viper.py:1374` to `1614`): `same_viper` returns False when either text is unreadable, no
     fallback to `norm_viper` or to the text as written (code read; direct calls: `#0 && a`, `old[l](x) == 1`,
     `x in s`, `a < b < c`, `s[i] == 0`, `|s| == 0` are not the same as themselves; `_canon_key` gives one unreadable
     text two different keys). `_first_clause_grouping_problem` returns True on a ValueError.
   - "Equal canonical form implies equal `norm_viper`": holds for every text whose quantifier binders hold no
     parenthesis (argument: the printed form keeps every token but the grouping parentheses, and every grouping
     parenthesis of the reader follows an operator, so `norm_viper` drops it too). Fuzz against a printer of my own
     with Viper's precedences (`H/fuzz.py`, `H/fuzz2.py`): 60000 random trees, 29537 canonical forms, 0 that hold two
     formulas, 0 that hold two `norm_viper` texts; 59072 rotated pairs (different formula, equal `norm_viper`) without
     `<==>`: 0 accepted as the same (with `<==>`: 169 of 39613, the 8 I printed all re-associations of `<==>`, see S3).
     The literal claim fails only for invalid Viper: `(forall k: Int ) x :: A)` and
     `forall k: Int ) x :: A` are `same_viper` and not `norm_viper`-equal (the binder list takes any token up to `::`).
   - Hand-written mutants through both lints (`H/fam.py`, `H/hand.py`, the g and p series): in no case did the tip
     refuse and the new lint accept. Per family and kind the new lint's accepted count is at most the tip's
     (189 mutants: tip 94 accepted, new 52).
   - Not determined by reading: the sites where the comparison classifies a row and a non-match falls to another rule
     (`struct_wf_member_array_row` 12098, `wf_store_assert_problem` 12129, `_payload_entries` 5957,
     `_is_block_site_of` 6265, `pure_guard_copy` 8920, `hva_seq_fact_problem` 16980). For the simple expected texts
     (`x != null`, an application) no readable regrouping exists, and a regrouped well-formedness in a bodiless method
     is refused by site 7; the implementer's 0 regressions over 5608 + 8249 mutants (2 per class) is the other
     evidence, which I did not rerun. What would settle it: the 8-per-class run of the implementer's section 3b.
   - One rule-local loosening, masked: `lint_viper.py:6453` now accepts `assert (perm(P(v)) >= write)` before a
     written `unfold` (the tip's `norm_viper` kept the parenthesis after `assert`). Same statement; and the file is
     refused by the predicate-name rule in both lints (`testdata/predicates/pred_rec_stack.vpr:120` with the parentheses
     added, linted in process at 13:22Z; my copy is deleted).
2. Closed for the four families: PASS as far as tested. Tip accepted, new refuses:
   - `alloc_struct` two-binder rows (matrix member `part_e/matrix_member_alloc.vpr:36`, array leaf
     `lint_step/real_five_global_shapes_g2.vpr:41`): antecedent cut and last-bound-only, plain spellings;
   - `copy_arr_int` (`part_e/real_scopy_two_arrays.vpr:49`, `:54`): `(0 <= k) && (k < n ==> R)` and
     `0 <= k && ((k < n) ==> (R))`, `requires` and `ensures`;
   - one-cell and array views (`S/base/vpr/tests/memory/struct_array_owner_beside.c.c++20.vpr:350`, `:351`): the
     first clause with `||` regrouped in plain spelling, `WF && G ==> L`, `(G ==> L0) && L1`; the range row as
     `(flag ==> lo <= v) && v <= hi` and `(RANGE ==> flag) ==> (range)`; the zero clause's `?:` with the comparison
     moved into the else branch; `(res != null) && WF` as `(res != null && res == null) || (...)`;
   - generated plain-spelling regroupings (parentheses dropped where precedence then regroups) and a negation moved
     over the next operator, on three real view files (`f_calloc`, `f_malloc`, `f_free`): 127 mutants, 0 accepted by
     the new lint (tip: 40); 12 of the 127 are not refused by a rule but crash the lint, in both versions, see S4.
   A plain spelling of the SAME formula stays accepted where the comparison is canonical (`(N && (C) ? v : 0)` for
   `((N && C) ? v : 0)` in the zero clause): correct.
3. The guard's written-text alternatives: YES, they accept rows the encoder does not write. B1 (a) is the one that
   changes the meaning into a wrong assumption. Others are in S1 and S2. Alternatives 2 and 3 themselves only accept
   the guard behind the null test of the SAME pointer (`((!(q == null)) && G(p)) ==> L` is refused, probe 6).
4. Not over-strict on real output: PASS on my sample. 446 files (every 37th of `S/base/vpr`, every 41st of
   `S/base/st`, the partnerless files): 0 problems under the new lint, rules stage (`H/sample-new.log`). The whole
   corpora are the other agent's.

## Should fix

S1. Site 7 is closed only for regroupings written with their parentheses. Dropping a pair regroups by precedence and
   leaves the form's text verbatim, so tokens = written. On `S/base/vpr/tests/memory/owning_field_get_bodiless.c.c++20.vpr:65`
   (bodiless `f_get__1`, a row the encoder writes whole), accepted by the complete lint
   (`CERASTES_JOBS=1 python3 -B scripts/lint_viper.py H/m/g65a.vpr H/m/g65c.vpr H/m/g65b.vpr` -> 1 problem in 3 files,
   g65b only):
   - g65a: `WF && ((G ==> len(member(res, 0)) == 1) && (len(member(res, 1)) == 1))`: the second length of a null
     result; this is the `((G ==> L1) && L2)` the report says is refused (it is, only when L1 keeps its parentheses:
     `GUARD_WRITTEN_RE` needs `==>(`);
   - g65c: `WF && G ==> L` (Viper: `(WF && G) ==> L`, the formula the 05:22Z lookbehind was reverted for).
   Over the three declared-function files of `H/hand.py` (logs `H/hand-new.keep.log`, `H/hand-base.log`): 62 mutants
   (parentheses dropped, or a negation moved over the next operator), 52 accepted (tip 54). An emitter that
   parenthesizes every node cannot write these; a printer change could.
S2. `grouping_form_problem` in isolation (`python3 -B H/probe.py S/audit-g-wt/scripts`, rows 2 to 5, 8, 10, 11, 14) accepts: a guard's consequent cut
   before a nested member's length `len(member(loc(member(p, 0), 0), 1)) == 1` or before the slot fact
   `p != loc(member(p, 0), 0)` (the check only knows `len(member(x,` and `forall k: Int :: {loc(member(x,`);
   `((R ==> A) && B)` for the one- and two-binder antecedents; a regrouped one-binder row beside a correct two-binder
   row (the one-binder written regex matches the tail `((0<=j)&&(j<4)))==>` of the two-binder antecedent, because
   `hi` admits `)`: a surplus written match pays for the missing one); a guard over a pointer text with `?`
   (no token, not judged). I found no real clause that reaches these outside the views (which have their exact
   first-clause check): not shown on real output. What would settle it: a declared `struct Out *get(void);` with a
   nested structure member, and the tg class on its `.vpr`.
S3. The reader. (i) A quantifier's binders are any tokens up to `::` (see question 1). (ii) After a quantifier's body
   the reader lets the enclosing level continue: `forall k: Int :: { f(k) } a != b < c` is read as
   `(forall ... a != b) < c` (`same_viper` True with that text), where Viper's body is `a != (b < c)`. (iii) `<==>` is
   read left-associative, Viper's is right-associative (`a <==> b <==> c` equals `(a <==> b) <==> c`). None is
   reachable with the texts the lint pins today (no quantifier is an operand of a comparison; no `<==>` in a trusted
   row of testdata), and all three are equal under `norm_viper` too.
S4. Not from this diff: the lint dies with an uncaught `ValueError` ("an unparenthesized mix of `&&` with `||` or
   `==>`") in `view_problem` at `sub = _flatten_and(rhs[1])` (`lint_viper.py:4956`; the tip's 4711) on a view's second
   clause whose pointer leaf row lost a parenthesis pair: 8 distinct mutants on 3 real files
   (`python3 -B H/crashchk.py S/audit-g-wt/scripts S`, same with `S/base-wt/scripts`). A traceback, so not an
   acceptance; whether every caller of the lint treats it as a refusal I did not check.
S5. Stale text: the block comment above `_CANON_TOKEN_RE` (`lint_viper.py:1377` to `1378`) still says an unreadable
   text is compared as written; the code and the docstring say it is never the same. The implementer's report section
   4 has the same old sentence.
S6. The report's counts to restate: "0 clean of 6292" and "0 of 1821 tg-trusted-other" are testdata figures.

## Notes

- A declared function's own contract clause is not pinned at all, by design (the implementer's section 6):
  `ensures !((res == null) ==> (...))` for `ensures (!(res == null)) ==> (...)` on
  `owning_field_get_bodiless.c.c++20.vpr:67` is accepted by both lints.
- Site 7 refuses a plain spelling of the same formula for its four forms
  (`(res != null && offset_of(res) < len(block_of(res))) ==> ...`): intended, the encoder never writes it.
- `TrustedGroupingTests` and `CanonViperTests` read non-vacuous (each family asserts a minimum of mutants seen; the
  unmutated file must be clean). I did not run them.

## Reproduced, and not

Reproduced: unreadable text is never the same (code and calls); the four families' closure on hand-written and
generated mutants (above); no real file refused in a 446-file sample; `clause-regrouped` in part:
`lint_mutate.py --new S/audit-g-wt --base S/base-wt --classes clause-regrouped --scope trusted --max-per-class 1
--seed 9 --jobs 1 scripts/testdata` -> 462 files, 411 clean, 198 mutants, clean under the new lint 0 (190 refused at
their line), clean under the tip 25, regressions 0 (`H/repro-regroup-all1.log`); and `heap_views` + `part_d` at 2 per
file: 46 mutants, 0 clean (`H/repro-regroup-part.log`).
Not reproduced: `clause-regrouped` 2426 -> 0 with every mutant (my full run hit my own 400 s limit and printed nothing);
tg 6292 -> 0 over testdata; the tip's 373 and 1414; the not-looser run over the 139 existing classes;
`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py`, `lintcmp.py`; the whole corpora; the
non-vacuity run against the base scripts.
Did not get to: `program_start`'s pointer leaf by hand (its two-binder and one-binder rows are refused by both lints
through the table rule); mixed `+`/`-` regroupings on real rows (the reader keeps them apart in the fuzz);
`S/base/st` with the tg classes.
