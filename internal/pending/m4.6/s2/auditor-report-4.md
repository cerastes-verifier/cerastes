BLOCKING 3 (by the briefing's rule: 1 with a false verdict on an emitted must-fail test; 2 where a program passes the
lint under (3)/(4) but Silicon's verdict does not change)

# Audit BL — M4.6 Part B's lint rules (snapshot bl1 124fb9c6 against b1 839235fe)

(Saved by the orchestrator from the auditor's hand-back; findings complete.) W = the main worktree, A =
`W/build/m4.6/s2/audit-b`, S = `/tmp/claude-1000/s/015643771245/scratchpad`. Lint runs `CERASTES_JOBS=1 python3
A/scripts/lint_viper.py <file.vpr>`, one at a time; Silicon at most 2 at once.

| question | result |
|---|---|
| (1) `exists` outside the blocks / freeing a precondition | none found (7 probes refused) |
| (2) second or altered `str_fz` block | none found (8 probes refused) |
| (3) a ghost the encoder never writes | passes found (item 2); Silicon's verdict unchanged |
| (4) a dropped or weakened string row; `assume`/`inhale` | item 1 (false verdict), item 3 (dropped call rows); every `inhale`/`assume` probe refused |
| (5) rule 2 turning a check into knowledge | no (plain `assert` only); the rule is too narrow (item 4) |

1. **BLOCKING. The nonzero row regrouped passes the lint, and an emitted must-fail test then verifies.**
   `A/scripts/lint_viper.py:17281`, `:18702`. `forall k :: {T} (A && B) ==> C` written `forall k :: {T} A && (B ==> C)`
   has the same normalized text, so 17281 counts it as the nonzero row and 18702 takes the line out of
   `lint_quantified_rows` (the rule that refuses regrouping elsewhere); `one_top_implication` (1782) is never applied.
   Passes in a `requires` (bodied or bodyless) and an owned `ensures`. Program `S/m/neg_regrouped.vpr` =
   `W/build/m4.6/s2/b1/vpr/tests/memory/negative/str_upcase_caller_char_unknown.c.c23.vpr` (`expect: error check @
   L17`) with line 142 regrouped, map untouched: lint clean; Silicon on the emitted file (`S/m/neg_faithful.vpr`) 1
   error (check at 105), on the changed file `finished verification successfully` (bodyless `f_upcase__1`: its
   `ensures` is assumed at the caller; the row now says every k is at or above the offset). Second pair:
   `S/m/t2_trusted_faithful_claim4.vpr` / `t3_trusted_regrouped_claim4.vpr`. Also clean: `r1_regroup_nonzero_requires`,
   `i15_nonzero_regroup_wrapped`, `b1_bodied_owned_ensures_regrouped` (fails at Silicon: fail closed). `lint_mutate.py
   --classes clause-regrouped --scope contracts` over `neg_faithful`, `str_array`, `str_owned`: 61 mutants, 6 clean,
   all the string nonzero rows (0 of 14 on a non-string trusted method). Candidate fix (scratch
   `S/fixlint/scripts/lint_viper.py`): require `one_top_implication(raw clause)` for the nonzero hits: the four refused,
   fixtures and `neg_faithful` clean, 47 string tests pass, `lint_mutate` 0 clean of 35; not run over the corpus.
2. **BLOCKING by rule (3); no verdict change. A ghost no binding wrote passes B6.** `lint_viper.py:17385-17392`,
   `:17158`: `_string_ghost_bound` takes the nearest assignment textually above the call, not along control flow, and
   does not look at the pointer temporary afterwards; `STR_OWN_GHOST_RE` does not tie `sl_<stem>` to `p_<stem>`. Clean:
   `S/m/g1b_if_else_literal_ghost_perm_inside.vpr`, `g2_goto_over_binding.vpr`, `g3_pointer_rewritten_after_binding.vpr`,
   `s1_own_ghost_other_length.vpr`, `s2_own_ghost_other_string.vpr`. No false verdict: the callee's bound, permission,
   terminator and nonzero `requires` fix the ghost uniquely (`S/m/stale_ghost5_rows_dropped.vpr` still fails at the
   callee's nonzero precondition) — only while item 1 is closed on the callee's side.
3. **BLOCKING by rule (4); no verdict change; the lint-owner's stated design. Dropped call rows pass:**
   `S/m/i9_perm_row_dropped.vpr` (NEW-P), `i10_call_T_N_dropped.vpr` (NEW-T, NEW-N), `i11_call_B_dropped.vpr` (NEW-B);
   `past_QBTN_dropped.vpr` (`str_call_offset_past.c` with NEW-Q, B, T, N dropped) still fails at Silicon, through the
   call line's `internal` entry, not the `out-of-bounds`/`precondition` one.
4. **Should fix. The lint refuses the encoder's own output for an ordinary C++ check.** `lint_viper.py:17317-17320`.
   `S/fp/fp.cpp`: `char buf[2] = {'a', 0}; size_t i = 1; CERASTES_CHECK(buf[i] == 0);` (no string) and
   `CERASTES_CHECK(s[i] == 0)` in a string function verify; the lint refuses lines 63 and 122 of `S/fp/fp.vpr` ("an
   `assert` of a string atom's terminator or nonzero row that is neither the return row ... nor the row of a call's
   temporaries"). Rule 2 admits the shape only when the index is a ghost formal. `check.sh:103` would fail at the first
   such test or doc example.
5. **Should fix. The proof did not run the regrouping class on string programs.** `check.sh:90` runs only
   `test_lint_mutate.py`; `StringClassTests` (`test_lint_mutate.py:808`) pins only `string-*` classes; `StringAtomTests`
   has no regrouping twin.
6. Note. An assigned ghost formal (`sl_a__0 := 0`, `S/m/s3_sl_formal_assigned.vpr`) passes the lint; Viper refuses it.
7. Note. 14 weakened conditions (three string classes only): killed 7; survived, real rule without a twin, 2 (the B6
   search continuing above the method's body; a bound row in an `ensures`); survived, redundant, 5.
8. Note. `test_viper_tokens.py:553` pins `42 + ("exists" in allowed["kw"])` (holds either way);
   `StringFzTests.test_the_constants_...` skips its S61 comparison when `internal/pending/m4.6/s1/s61/str_fz*.vpr` are
   absent; its `build/vpr` loop ran over nothing.
9. Note. `W/build/m4.6/s2/lint-owner-2/mutcheck-new.log` is stale ("SURVIVED B5 user check local off"; re-run: killed).
10. Note. An unused `str_fz_uchar` block passes (`S/m/e8_uchar_block_added_unused.vpr`): fixed text, harmless.
11. Not determined, not this diff: on user-declared trusted methods `lint_mutate`'s `ensures-false`, `row-dropped`,
    `row-doubled` have clean mutants on range-atom rows (8/17/11 on `f_upcase__1`; 10/21/12 on `forall_trusted_decl`);
    none on a string row.

Rule-by-rule mutants that pass: B1 none; B2 none; B3 none (a wrong but pure end passes and Silicon checks it); B4 none;
B5 item 1; B6 items 2 and 6; B7/NEW-P dropping passes (item 3); rule 2 only plain asserts. Disclosure: two git-ignored
`__pycache__` dirs were created in A/scripts (remove with `rm -r A/scripts/__pycache__ A/scripts/viper_tokens/__pycache__`).
