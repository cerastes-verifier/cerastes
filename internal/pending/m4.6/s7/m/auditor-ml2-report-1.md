# Re-read ML2 (M4.6 session 7): the fix of Audit ML's B1 and should-fix 1 and 2

Auditor: soundness-auditor, read-only. Start 14:22:49Z, report 14:34Z (2026-12-19). No advisor call. Machine share kept
(one lint at a time, CERASTES_JOBS=1, no `run_tests.py`, no Silicon run: no escape linted clean). Nothing written under
the repository; my files are in `X = /tmp/claude-1000/s/069860729182/scratchpad/ml2`.
S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7`; audited:
`S/lint-owner-m3/fix-b1.diff` as applied in `S/lint-owner-m3/tree/scripts/lint_viper.py` (T below).

## Verdict: PASS (0 blocking)

B1 is closed in the private tree, should-fix 1 and 2 are done. 2 should-fix, 5 notes.

## The four questions

1. Every clause accounted for, in each case: yes, as far as read and tested.
   - neither: `lint_entry_account` (T:20878) refuses every clause before the thirteen rows; rule P reads the thirteen
     and now `decreases _` as text (T:20822).
   - literals, no global: `lint_literals` requires the `ensures` rows to be `F{L}G+` (T:19810), every row of a run goes
     through `_lit_run_problems` (T:19468-19548: exact text or a report, no silent skip); the account is a second reader.
   - globals, and both: `lint_globals` reads the visible clauses (clause 0 against the facts atoms, T:2845; a declared
     global with no row is reported, so the facts compare cannot be skipped in a clean file), the literal rule the rest.
   - Tested: 158 hand-written escapes over the neither, literals and globals cases (and a declared `GB_` or `LIT_`
     with no rows added to each), all refused; 5 controls clean (`X/esc/`, `X/esc-new.txt`).
     In the both-case graft a stray clause at each of the 11 positions is refused, for two clause texts (`X/probe3.py`).
2. `_argv_has_globals` against `lint_globals`: no disagreement in the hole's direction found. By reading, the two loops
   are the same predicate (T:20859-20869, T:2644-2662); `lint_globals` runs on the masked view (T:21251, 21292) and the
   copy on the raw source, but a masked line starts a clause or is a body row, so it cannot match `GB_DECL_RE`. By
   test (`X/agree.py`): 423 files (125 real, Audit ML's 127 escapes, my 163, the corpus), 408 with the entry's
   arguments: 2 differences, both `has_globals` False because rule P had already refused the file (`*_dec_cont`), none
   True where `lint_globals` has no global. Nothing pins the agreement (should-fix 1).
3. A masked line carrying an unread clause: none found. Literal rule: a claimed line of `program_start` is in a run;
   with no declared literal every run is reported (T:19787-19790), with literals each row is compared as text or
   reported. Escapes that name `LIT_1` and state `false`, a second liveness share, another value, on one or two lines,
   at the head, in the middle and before the thirteen: all refused by the literal rule (the account silent, as
   designed). Read-only rule: it masks nothing without a tag, and a tag needs a declared `GB_` (T:20156, 20173), so it
   claims nothing when the account is active; no file of the 423 has a read-only masked line without a global.
4. Regression on real Part M output: none. T lints all 86 files of `S/lint-owner-m2/vpr3` and all 39
   `S/il-analyst-m2/st/ma_*.vpr` clean (`X/reg-new.txt`, 125 lines "1 files clean"). The account alone fires on 0 of
   the files with the entry's arguments in vpr3 (86), `ma_` (38), `S/m3` (210) and Part L1's output
   `S/il-analyst-l1` (227, of which 46 literals only, 13 with read-only blocks) (`X/acct.py`). By construction the fix
   changes nothing for a `program_start` without formals (`before` is set only in `_lint_argv_start`).

## Should fix

1. T:20859 `_argv_has_globals` copies `lint_globals`' predicate and nothing ties the two (the implementer's own
   caveat; a True with no global in `lint_globals` reopens B1). `lint_globals` already returns `bool(gbs)` (T:21292,
   its first value): compare it with `args.has_globals` when the entry's arguments are present and rule P reached its
   rows, and refuse on a difference (fail closed), with a twin. `test_P_the_four_cases_each_clause_has_one_reader`
   checks `has_globals` against the expected value only, not against `lint_globals`.
2. `test_P_a_literal_row_is_claimed_by_the_literal_rule_and_a_clause_that_is_not_one_is_not`
   (`T/../test_lint_viper.py`, EntryArgsTests): its first half asserts only that some problem exists. The dependency
   the account rests on (a line the literal rule masks is accepted or reported by that rule) is not tested as such:
   assert the literal rule's message at the clause's line, that the account says nothing there, and the same with the
   account ablated. My escapes `argv_lit_{head,mid,b13}_lit*` and `argv_lit_head_lit2line` show it holds for these.

## Notes

- N1. Not landed: the worktree's `scripts/lint_viper.py` holds neither `lint_entry_args` nor `lint_entry_account`
  (grep count 0 at 14:33Z). This verdict is about the private tree; `combined.diff` (the port) was not read.
- N2. Globals case, stray first clause: refused at the NEXT line (the real facts row, "a `program_start` row is ...")
  and the facts-row message does not appear (the facts are unknown once a row is wrong). Diagnostic only.
- N3. Read-only programs with the entry's arguments exist only in Part L1's output, which this tree does not lint
  clean for other reasons (controls: 2 and 3 problems). There, `ensures false` at each of the 8 and 15 positions adds
  a new problem (`X/probe4.py`). Not determined: a clean control for that case; it needs L1's rules and this fix in
  one tree.
- N4. No compiled program with a global and a literal beside the entry's arguments in vpr3 or `ma_`; the both case
  rests on the test's graft. L1's output has 5 such files (with read-only blocks); see N3.
- N5. A line between the head and the first clause that starts no clause is skipped by `clause_texts` (T:1729, no
  clause yet to join it to); `returns (r: Int)` there is refused by the token-level rule alone. Harmless text, one
  layer; older than the fix.

## Reproduced / not reproduced

Reproduced on T with the pinned tools: Audit ML's 11 formerly clean escapes (g01, k11, k12, f01, f02, f05, f06, x12,
the three `f2_argv_*`) each refused with one problem, the account's; the 125 real files clean; `EntryArgsTests` and
`ArgClassTests`, 39 tests OK in 44 s (the four new twins and the stray-clause class test among them).
Not reproduced: the 2617-test run, the mutant battery and its counts (28 / 364, 12 clean under ablation), the
ablation copy in `S/lint-owner-m3/abl/`, the other 116 escapes of Audit ML, the base corpora, `lintcmp.py`.
Not got to: C++ (`nullptr`) variants as escapes of their own, the struct and matrix group parsers of
`_lint_globals_rows` beside the entry rows, `lint_mutate.py`'s two new classes read line by line.
