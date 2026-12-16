BLOCKING 1 (by Audit BL's rule (4): a weakened call row passes the lint; Silicon's verdict does not change, the reported category does)

# Soundness re-read BL2 — Audit BL's lint fixes (bl1 124fb9c6 to bl2 b57a45b3) and the range-parameter fix (b2 18196045 to b3 54cd2383)

W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, A = `W/build/m4.6/s2/audit-b` (at b57a45b3; its
`scripts/lint_viper.py` has the sha256 of W's, da4f4d4e…), S = `/tmp/claude-1000/s/015643771245/scratchpad`, my scratch
`S/bl2/` (`p/` hand-made Viper, `fr/` encoder outputs, `e/` Part 2, `gen*.py`, `run.sh`, `sil.sh`). Every lint run
`CERASTES_JOBS=1 PYTHONDONTWRITEBYTECODE=1 python3 A/scripts/lint_viper.py <file>`; at most 2 verifier runs at once; the
frozen b3 binary's sha256 is 7937a836…6b1c as briefed. Nothing in the repository was written.

| question | result |
|---|---|
| Audit BL items 1 to 3 and 6 refused now | yes, all 20 programs (reproduced) |
| `fp.vpr` clean | yes (reproduced) |
| (a) a string row regrouped or weakened passes | **yes for NEW-B and NEW-Q** (item 1); no for the callee's rows and NEW-N |
| (b) a ghost that is not the binding's value passes | none found |
| (c) a dropped call row passes | none found |
| a fix refuses the encoder's own output | not in the corpus (reproduced); **yes outside it** (item 2: three ordinary shapes are new with this fix) |
| Part 2: an assignment form escapes the new test | none of 65 forms |
| Part 2: the fix changes anything else | no: only accepted-to-refused; the emitted text of accepted forms is byte-identical to b2's |

## Blocking

1. **NEW-B and NEW-Q with the negation regrouped pass the lint** (the same weakness as Audit BL's item 1, on the two
   rows the new call rule compares by normalized text). `A/scripts/lint_viper.py:17460` (NEW-Q,
   `norm_viper(qm.group("e")) != norm_viper(...)`) and `:17466` (`need["NEW-B"] = norm_viper(...)`, looked up in `rows`,
   which `:17439` fills through `str_row_norm`, a marker for `forall` rows only). `norm_viper` drops grouping
   parentheses, so `!((X) || (Y))` and `(!(X)) || (Y)` are one text. The docstring of `str_row_norm` (17153) argues
   that the bound and terminator rows have one meaning per text; that holds for the callee's rows, not for these two.
   - `S/bl2/p/p01_newB_regroup_iii.vpr` (`S/m/stale_sanity.vpr`, line 193:
     `assert (!(t__7 < 0)) || (18446744073709551615 < (t__7 + 1))`): lint clean. The row now says `0 <= t__7`.
   - `S/bl2/p/p02_newQ_regroup_ii.vpr` (`W/build/m4.6/s2/b3f/vpr/tests/memory/str_call_offset.c.c23.vpr`, line 143:
     `assert (!(offset_of(t__1) < offset_of(p_s__0))) || ((offset_of(p_s__0) + sl_s__0) < offset_of(t__1))`): lint
     clean. The row now says only that the pointer is not before the string's start.
   - `S/bl2/p/p03_newB_regroup_ii.vpr` (the same file, line 145): lint clean.
   - `S/bl2/p/past_Q_regrouped.vpr` and `past_QB_regrouped.vpr` (the must-fail
     `b3f/vpr/tests/memory/negative/str_call_offset_past.c.c23.vpr`, `expect: error out-of-bounds @ L26`, lines 149
     and 151 regrouped, maps untouched): lint clean. Silicon (`S/bl2/sil.sh`, logs `p/*.sil.log`): the emitted file
     fails at 149 (NEW-Q, map category `out-of-bounds`); `past_Q_regrouped` fails at 151 (NEW-B, map category
     `internal`); `past_QB_regrouped` fails at 151. The verdict stays "error"; the category the user would read
     changes from `out-of-bounds` to `internal`.
   No false verdict: the callee's `requires` holds the bound row (B5, and item 1's fix closed its regrouping), so a
   ghost out of range still fails at the call. Why the proof missed it: `lint_mutate.py` has the scopes `trusted` and
   `contracts` only (no body rows), and the twins of `test_each_row_a_string_call_carries_is_required` drop or replace
   NEW-B and NEW-Q, none regroups. Candidate fix (not tried): compare the two rows as written, the way
   `STR_PERM_ROW_RE` and the binding regexes do, or require the text to be `!(`…`)` with that parenthesis closing at
   the end of the row.

## Should fix

2. **The lint refuses the encoder's own output for a string call that shares a full expression with another call;
   three of the shapes are new with this fix.** `A/scripts/lint_viper.py:17441-17444` (new: a call between the binding
   and the call is "no row of the call") and `:17394-17416` (`_string_call_follows`, already in bl1). The lowering
   writes the rows of every call of a full expression first and the calls after them
   (`S/bl2/fr/out/fr16_call_in_return.c.vpr:343-362`: NEW-P, binding, rows, `t__9 := f_two__1()`, then
   `t__8 := f_my_strlen__0(t__5, t__4, t__7)`). Programs in `S/bl2/fr/` (C23, frozen b3, `gen4.py`/`gen5.py`):
   - new at bl2 (no string message from the bl1 lint; refused at the call line): `fr16`
     `return my_strlen(b) + (size_t)two();`, `fr30` `(size_t)two() + my_strlen(b)`, `fr37`
     `idz(my_strlen(b), (size_t)two())`;
   - refused by bl1 too (`_string_call_follows`), and now by both rules: `fr11` `my_strlen(b) + my_strlen(b + 1)`,
     `fr31` `my_strlen(b) + my_strlen(d)`, `fr32` `my_strlen(b) == my_strlen(d)`, `fr36`
     `my_strlen(s) + my_strlen(t)` (own strings).
   `fr16` and `fr11` verify on frozen b3 (exit 0, "verified (6 functions…)"), so these are must-verify programs. Clean:
   22 other outputs (a call, a conditional, `x++`, a store or a heap read in a later argument; two string arguments
   of one call in every mix of array, own and range; a nested string call; a short-circuit; a loop; calls in
   separate statements; the three C++ contracts that restate the terminator; `fr21` with both user checks of BL's
   item 4). The proof over b3f holds because no test has this shape; `check.sh`'s lint would fail at the first test or
   doc example that writes `strlen(a) + strlen(b)`. The orchestrator's choice: the lint admits other calls between the
   rows and the call (the callee's `requires` are checked at the call whatever the heap did, and the ghost is still
   the binding's value), or the lowering writes a call's rows right above it, or the encoder refuses the shape. The
   attribution to bl1 was read from a scratch copy of the bl1 scripts (`S/bl2/bl1src`), whose prelude and token
   messages are artifacts of the copy; its string rules ran.
3. **The direct stepped form has no pin of its own.** `p++; return my_strlen(p);` over a range parameter is accepted
   by the new arm (`str_nonstep`, not `str_written`) and verifies; the pins are the two refusals and
   `r = p; p++; my_strlen(r)`. Candidates from `S/bl2/e/`: `V_v01.c` (`ensures r <= 2`, verifies), `V_v01f.c`
   (`ensures r <= 1`, postcondition error), `V_v02f.c` (`p += 4`, out-of-bounds "not shown to hold a terminator").

## Notes

4. Part 2, new conservative refusals of true programs (flow-insensitive, as for locals): a write after the last string
   call (`size_t n = my_strlen(p); p = b; return n;`, `G_d06`) and a write after a local took the value
   (`const char *r = p; p = b; return my_strlen(r);`, `G_l03`, `G_l05`) were accepted by b2 and are refused by b3.
   Fail closed, with the message at the call.
5. Part 2, the message names `++`, `--`, `+=`, `-=`; `p = p + 1`, `p = &p[1]`, `p = 1 + p`, `p = p + c` are steps too
   (`note_local_write`'s step form, `encode.cpp` 19980 in b3) and are accepted.
6. Part 2, `u.var->address_taken` in the new arm (`encode.cpp` 20381 in b3) is not reached by any probe:
   `string_shape` refuses first ("the parameter's address is taken", `G_d10`), and a local initialized from such a
   parameter has no root (`G_l07`). Not determined whether any path sets `address_taken` after `string_shape` ran; a
   probe that fires the arm would settle it.
7. `lint_mutate`'s own line in `W/build/m4.6/s2/lint-owner-3/lm-show.log:1` says "24 ROWS NOT READ: the battery misses
   them"; the report does not mention it. They are the 6 clauses of `function str_fz_schar` in 4 of the 5 files
   (counted with `row_coverage`), which the fixed-text rule B1 reads. No gap.
8. Item 4's hand-over to the quantifier rules holds: a nonzero-shaped row over a name that is no ghost length is
   refused in a `requires`, an `ensures` and a body `assert`, plain and regrouped (`p08a`, `p08b`, `p30`, `p31`, `p33`);
   a terminator-shaped `ensures` over an integer formal is clean (`p32`), as designed.
9. The hoisted layout of item 2 also means a ghost bound before another call of the same expression is checked only
   by Silicon's own precondition check at the call (`call.precondition`, `internal`) if that call changes the buffer.
   Fail closed; the lowering's, not this diff's.

## Part 1, what I ran

- Audit BL's 81 programs and `fp.vpr`, one at a time (`S/bl2/probes-all.txt`): 16 clean, the same 16 the lint-owner
  lists (fp, e8, m5, m6c, m6e, neg_faithful, r3, sanity_owned, stale_sanity, t0, t2, two_sanity, u2, u3, u4, u8).
  Refused: item 1 `neg_regrouped`, `r1`, `r2`, `i15`, `t1`, `t3`, `b1`; item 2 `g1`, `g1b`, `g2`, `g3`, `g4`, `g5`,
  `s1`, `s2`; item 3 `i9`, `i10`, `i11`, `past_QBTN_dropped`, `stale_ghost5_rows_dropped`; item 6 `s3`.
- New hand-made programs (`S/bl2/p/`, `gen.py`, verdicts in `probes-new1.txt`): (a) `p10` and `p13` (the nonzero and
  the value-permission `requires` with the implication inside a wrapping parenthesis) refused, `p14` (NEW-N
  regrouped) refused, `p01` to `p03` clean (item 1); (b) `p04`, `p05`, `p05b` (a second statement after `;` rewrites
  the ghost or the pointer) and `p21` (a `// /*` line) refused by record 0067's one-statement and block-comment
  rules; (c) `p06` (a call followed by `; assert true`, rows dropped), `p07` (a call over two lines, rows dropped),
  `p06b` (rows blanked) refused.
- By reading `_string_call_problem` (17419-17470): between the binding and the call every line is blank, an `assert`
  or an assignment to a temporary other than the pointer and the ghost, anything else is refused, and the nearest
  assignment to the ghost must be one of the two binding forms over the same pointer; with one statement per line
  (0067) I see no way to change the ghost, the pointer or the heap between the binding and the call. The end term of
  the binding is `str_fz_end_problem`'s (unchanged; an unbalanced `E` is refused there).
- The corpus: the 216 files of `b3f/vpr` and the 19 of `b3f/selftest` that hold `sl_` or `str_fz_` are clean
  (`corpus-str-vpr.log`, `corpus-str-selftest.log`); `b3f/selftest/*.vpr`: 4474 files clean, exit 0
  (`corpus-full-selftest.log`); `b3f/vpr`: 11073 files clean (run 20261216T072515Z-2c9a0b2f), exit 0, 16.5 minutes (`corpus-full-vpr.log`). By reading the diff, a file with neither `sl_` nor `str_fz_` can
  only lose refusals (every new refusal needs an `sl_` name, a binding line or a callee with a ghost formal).
- `A/scripts/test_lint_viper.py StringAtomTests`: 33 tests OK; `A/scripts/test_lint_mutate.py StringClassTests`: 5
  tests OK (`TMPDIR` in my scratch).
- Encoder outputs: 29 programs through frozen b3 without Silicon (`--cerastes_verify_selftest=silicon_timeout
  --keep-vpr`), each linted (`fr/lint-fr.txt`, `fr/lint-fr2.txt`): 22 clean, 7 refused (item 2).

## Part 2, what I ran (frozen b3; `S/bl2/e/`, `gen2.py`, `gen3.py`, `acc-summary.txt`)

- 65 write forms of a range parameter `p` used as a string root (51 C23, 7 with loops and a measure, 7 C++20), each
  also with `p` as a string-atom parameter, where `vir::assigned_params` decides. The string-atom variant refuses all
  65. The range variant accepts 11, every one a step and nothing else (`p++`, `++p`, `p += 1`, `p = p + 1`,
  `p = &p[1]`, `p = 1 + p`, `p = p + c`, `p--; p -= 1; p = p - 1`, `r = p; p++`, `p++; r = p`, `auto r = p; p++`);
  refuses 43 with the new message (assignment as a statement, as a value, in a condition, in a comma, in `?:`, `&&`,
  `switch`, `goto`, `do`, `while`, the three clauses of a `for`, a declaration's initializer, from a call's result,
  from another range parameter, `p++` as a value, `p = p + 1 - 1`, before or after the call, through one or two
  locals, brace and `auto` initializers in C++); refuses 11 for another reason before the test is reached (the
  argument is itself an assignment or `p++`; the address is taken; self-assignment; C++ references and a lambda are
  unsupported; three loops without a measure, re-run with one and refused by the new message).
- Both write sites (`encode.cpp` 35099 and 35623-35636 in b3) are the only builders of an assignment, a step or a
  compound assignment of a local (six `b_.` calls), and each records the write.
- Verification, 10 runs: `V_v00` (`my_strlen(p)`, `r <= 3`), `V_v01` (`p++`, `r <= 2`), `V_v03`
  (`r = p; p += 4; my_strlen(r)`, `r <= 3`), `V_v04` (`p++; r = p`, `r <= 2`) verify; `V_v00f`, `V_v01f`, `V_v03f`,
  `V_v04f` (each bound one lower) fail at the postcondition; `V_v02f` (`p += 4`) and `V_v05f`
  (`p = p + 3; p = p + 1`) fail out-of-bounds. (Line 15 of every file is my helper `id`, which fails on its own:
  ignore it.)
- b2 against b3 on 11 forms: the 7 non-step forms go from accepted to refused, the 4 step forms stay accepted, and
  their emitted Viper is byte-identical.
- The two pins `tests/memory/negative/str_reject_arg_range_param_assigned.c` and `…_assigned_local.c`: rejected
  `cerastes-string` at L18 and L19 in c23 and c++20 on frozen b3 (copies under `S/bl2/e/pins/`).

## Not reproduced

`test_lint_viper.py` whole (2339), `test_lint_mutate.py` whole (64), `test_viper_tokens.py` and its corpus test,
the lint-owner's `mutcheck.py` (24 of 24), `lint_mutate --classes clause-regrouped` as a command (its test in
`StringClassTests` ran), the b1 and b3 string-file lints, `scripts/check.sh`, the b3 test runs of the test-mutator.

## Disclosure

`A/scripts/__pycache__/run_tests.cpython-314.pyc` (01:00:06, before this re-read) was there when I started; I
created none. Processes: none left running (the lint, verifier and Silicon runs all ended; checked with `pgrep`).

# Re-read of the fix

PASS

Snapshot `refs/tmp/m4.6-s2-bl3` (cefd6b20) against bl2 (b57a45b3); the audit worktree A is at cefd6b20 and its
`scripts/lint_viper.py` has the sha256 of W's (4ac4ec2e…). The diff is `_string_call_problem` only: NEW-B is looked up
in `exact` (the asserts between the binding and the call, whitespace out, every parenthesis kept), NEW-Q is compared
the same way on the line right above the own binding; one twin. Same rules as before (one job, no bytecode, at most 2
Silicon runs, scratch only). No blocking item, no new should-fix.

| question | result |
|---|---|
| the five programs of blocking item 1 | all refused: `p01`, `p03` "NEW-B is missing"; `p02`, `past_Q_regrouped`, `past_QB_regrouped` "NEW-Q … is not right above the binding"; the three faithful bases stay clean |
| NEW-B or NEW-Q weakened another way | none passes (25 probes) |
| the bound row, the terminator row, NEW-T regrouped with another meaning | none type-checks |
| the fix refuses the encoder's own rows | no |

- **NEW-B and NEW-Q** (`S/bl2/q/`, `gen6.py`, verdicts in `probes-bl3.txt`). Refused by the rule: a redundant
  parenthesis (`b01`, `q01`, `q09`), swapped disjuncts or operands (`b02`, `b12`, `q02`), `|| true` (`b03`, `q03`), the
  plain spelling without parentheses (`b04`), the negation on the first operand only, bare or wrapped (`b05`, `q05`),
  a conjunct inside (`b06`), another literal or temporary (`b10`, `b11`), a double negation (`b13`), the whole row
  wrapped (`b14`), a regrouped sum (`q04`), one half dropped (`q07`). Refused by other rules: a tab (`b07`, record
  0067), and a no-break space, a form feed, a vertical tab and U+2028 (`b08`, `b09`, `b16`, `b15`, `q08`), which
  Silicon's parser rejects in the lint's token check. Clean: more spaces around the same text (`q06`), the same
  meaning. With the text fixed up to whitespace, a different token stream would need a space inside a name, a number
  or an operator, which does not parse.
- **The bound row** `0 <= SL && SL + 1 <= MAX` has 14 groupings; one is well-typed (`&&` needs two comparisons, and
  only `(0 <= SL)` and `((SL + 1) <= MAX)` are). Five of the others, written into the callee's `requires`
  (`q/r02` to `r06`), pass the lint and are refused by Silicon's type checker ("found incompatible type", exit 1,
  `q/*.sil.log`): they are no programs. **The terminator row and NEW-T** hold one `+` inside a call's argument, one
  field access and one `==`: grouping parentheses cannot change them. (My two redundant-parenthesis spellings `r07`,
  `r08` are refused by a 0067 line rule; same meaning, hand-made.)
- **The encoder's own rows.** The 216 string files of `b3f/vpr` and the 19 of `b3f/selftest` are clean under bl3
  (`bl3-corpus-str-vpr.log`, `bl3-corpus-str-selftest.log`). I did not re-run the full 11073 and 4474 under bl3: the
  diff is reached only at a call of a callee with a ghost formal, so the string files are the whole of what can
  change, and I ran both in full under bl2. The lint-owner's two logs are dated after the lint's last change. My 29
  encoder outputs: the same 22 clean and the same 7 refused as under bl2, none of the 7 for NEW-B or NEW-Q (the
  deferred should-fix 2).
- `A/scripts/test_lint_viper.py StringAtomTests`: 34 tests OK (the 33 and the new twin).

Not reproduced: the whole `test_lint_viper.py` (2340), `test_lint_mutate.py`, `test_viper_tokens.py` and its corpus
test, the two `mutcheck.py` conditions. Processes: none left running. Nothing in the repository was written.
