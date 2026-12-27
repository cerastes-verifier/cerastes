# il-analyst (3rd instance), Part D (order D): report

Worked only in D = build/m4.5e1f/s1/d-wt, base a1da46884a.  No commit, no stage.  W not touched except the files under build/m4.5e1f/s1.

## Change (D/src/vir/lower.cpp, call_atoms)
- Two lambdas, `leaf_text` and `leaf_marked_rows` (the old "4b." text, factored), and `owned_first(x)` =
  range && owns part (`owns_range`, the element atom) && !site_array && !synth.
- "1.": for owned_first atoms every leaf's marked rows (value, flag; inside `if (g) { }` per leaf) are emitted before the
  shape row.  "4b." skips them; length facts, flag rows, type-range rows unchanged.  `reads_range` and array parts unchanged.
- Texts, categories, positions unchanged.  Operands: base, count, offset are bound in the setup loop before "1." (ghost length
  of a string argument too), so nothing moved reads a later binding.

## Self-test (selftest_cases{30,34,36,37,38,43,69,71,108}.inc)
- t-a.md 5 groups B, C, D, E re-indexed (index and count only).
- THREE listed values were wrong (they select another row): e2c3b2_struct_sep_cell_first_fail / _last_fail are 29U,16U
  (t-a: 17 = the separation row of leaf y), e2c3b2_struct_sep_ranges_fail 26U,12U (t-a: 14 = `none < amount`).
  Evidence: the inverse's header line differed from the base's; with 16/12 the same map row is selected.
- Descriptions/comments that said the shape row fails for an owned range: corrected.
- 6 new cases at the end of define_least_cases (cases108; selftest.cpp untouched): orderd_struct_forward{,_one_more_fail},
  orderd_guarded_forward{,_one_more_fail} (text check: `if (g) {` marked rows `}` then the shape row), orderd_two_owned{,_second_more_fail}.

## Proofs
- build (-Werror): ok.  scripts/format.sh --check in D: "169 files conform".  Self-test: 5547 cases, 1717 rejections, 0 problems.
- unorderd.py st-new st-base: 0 refused.  354 programs differ; 328 byte for byte restored (with maps); 26 differ ONLY in header
  lines, body and map identical after the inverse (il-analyst-d/classify.py): 20 of t-a group A (expected row now the first marked
  value row, `assertion.false` to `insufficient.permission`), 6 of group C (fewer `expect:` lines); 19 of the 26 also differ in
  the corrected description (line 1).  New: the 6 orderd programs.  Logs: il-analyst-d/unorderd2.log, vd-selftest.txt.
- Patch: il-analyst-d/partd.patch (diff against a1da46884a, src only; `git apply --check` on W: clean at the time of making).

## "Can a wrong call report nothing now?"  No.
- Only asserts move, and no statement between the old and new place changes the heap (bindings of locals, case splits, and
  Part A's pure least `inhale`, which grants no permission).  A moved row that fails is reported and ends its path; one that
  passes leaves every later row to be checked in the same state.
- The one new shape of failure that could be unmapped is the `if (g)` statement (no position-map entry: `if.failed` would be
  exit 3) now evaluating the guard before the shape row.  It cannot fail: a range atom's guard reads no memory
  (encode.cpp 28592-28611, 0060 item 4); probes il-analyst-d/probes/g_range.c, g_member.c are refused
  (`unsupported_annotation`) on the pre-change binary.  Cell atoms have no marked rows.

## Silicon
- All 360 changed or new self-test programs through Silicon (run_tests.py -j 1 under memrun): 76 passed, 0 failed
  (the re-indexed, expected-row-changed and orderd cases; il-analyst-d/silicon1.log), then 284 passed, 0 failed (the rest,
  130 verified and 154 failing elsewhere; il-analyst-d/silicon2.log).  Finished by 2026-12-27 01:20 UTC.

## Notes for others
- `unorderd.py` cannot byte-restore the 26 header-only programs: the V-D proof over the self-test must allow them.
- The patch leaves selftest.cpp, lowered.h and emit.cpp untouched.
- record item 4 names the element atom: `owned_first` takes it (AtomKind of an element atom is a range atom).
- Not run: the self-test's lint, test programs under tests/, any regeneration of the corpus, clang-format other than the
  pinned one.  No counsel call, no other agent.
