# Re-read ML3 (M4.6 session 7): the port of Part M's lint rules and ML2's two should-fix items

Auditor: soundness-auditor, read-only. Start 16:07:47Z, report 16:13Z (2026-12-19). No advisor call. Machine share kept
(one lint process at a time, CERASTES_JOBS=1, python3 -B, no `run_tests.py`, no Silicon run). Nothing written under the
repository (`git status --short` hash equal before and after my runs; no new `__pycache__` under `$W/scripts`).
W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, S = `$W/build/m4.6/s7`,
T = `$S/lint-owner-m3/tree/scripts` (the private tree ML2 passed), P = the ported state (`refs/tmp/m4.6-s7-mlint`,
e920ec92), my files X = `/tmp/claude-1000/s/069860729182/scratchpad/ml3`.

## Verdict: PASS (0 blocking)

No blocking item, no should-fix. 4 notes.

## Question 1: is P's lint_viper.py T's plus only the SF1 check and comment changes? Yes.

`diff T/lint_viper.py P:scripts/lint_viper.py` is 4 hunks, 17 added lines, 0 removed, 0 changed, all of them SF1:
- P:20763-20764: two new fields of `EntryArgs`, `rows_read: bool = False` and `head: int = 0` (inserted before
  `has_globals`; `EntryArgs` is built in one place, `EntryArgs()` at P:21002, with no positional argument, so the
  insertion shifts nothing);
- P:20897-20908: `_argv_globals_disagree` and `lint_entry_globals_agree`;
- P:20936: `out.rows_read, out.head = True, d.line` in `_lint_argv_start`, after `out.has_globals` is set;
- P:21309: the call `lint_entry_globals_agree(args, has_globals, add)` right after `lint_globals`.
No other difference, comment or code. (Base 2b679a72 to T: 460 changed lines; base to P: 477 = 460 + 17.) The Audit G S5
comment above `_CANON_TOKEN_RE` is in both T and P with the same text, and differs from the base.
Other files: `lint_mutate.py` and `test_lint_mutate.py` are byte-identical in T and P; `testdata/part_m_args/` (16 files)
is identical in T, P and the worktree; `test_lint_viper.py` differs in two hunks only, both in `EntryArgsTests`: the
SF2 strengthening of `test_P_a_literal_row_is_claimed_...` (3 clauses x 2 positions x real and account-ablated: the
literal rule's message at the clause's line, no account message; plus one added assertion that `ensures true` draws no
literal-rule message) and the new twin `test_P_the_accounts_copy_of_the_globals_predicate_is_lint_globals_own`.
The worktree's four script files equal the ref (`git diff --quiet refs/tmp/m4.6-s7-mlint -- scripts/<f>`, each).

## Question 2: does `lint_entry_globals_agree` refuse on any disagreement, both ways, and only add refusals? Yes.

By reading (P:20897-20908, 20936, 21155, 21308-21309):
- The check is `args.rows_read and args.has_globals != globals_read` -> `add(args.head, ...)`. `globals_read` is
  `lint_globals`' first return value; `_lint_globals_rows` has two returns only, `False, None` under `not gbs`
  (P:2668) and `bool(gbs), facts_atoms` (P:2926), so it is `bool(gbs)` on every path.
- It cannot make the account skip a clause: it runs after `lint_entry_account` (P:21155 against P:21309), it writes no
  field of `args` and nothing global, and the two new fields are read nowhere else (`rows_read`: P:20905 only;
  `args.head`: P:20906 only). Its only effect is a call of `_lint_vpr_once`'s own `add`.
- Not compared: `rows_read` False. That is (a) no entry's arguments (rule P not run, the account does not apply), or
  (b) rule P returned before the rows; both early returns of `_lint_argv_start` follow an `add` (P:20917-20919,
  P:20924-20925), so the file is already refused.
By test (`X/probe.py`, output `X/probe.out`; the real module, patched as the twin patches it):
- truth table of the function over (rows_read, copy, read): refused exactly on (True, False, True) and
  (True, True, False), at `head`; `args` unchanged in all 8 cases;
- 423 files (Audit ML's 127 escapes, ML2's 163, vpr3's 86, `$S/m3/st/ma_*` 39, the 8 corpus programs): 0
  disagreements; with the comparison ablated the problem list of every file is the same as with it (0 files lose a
  problem, 0 gain one), so it changes nothing on real output or on any escape; 15 files have the entry's arguments
  and `rows_read` False, none of them clean;
- a lying copy on every file where rule P reached the rows: forced True where `lint_globals` reads no global: 281 of
  281 refused by the comparison (103 + 69 + 70 + 34 + 5), at the head's line; forced False where it reads one: 112
  of 112 refused (2 + 88 + 16 + 4 + 2); no spurious report when the lie is the truth. With the lie True and the
  comparison ablated 154 of those files lint clean (the account is off), with the comparison live none does: the
  comparison is the only pin, as the twin claims.
- `python3 -B -m unittest test_lint_viper.EntryArgsTests` on `$W/scripts`: Ran 33 tests in 8.5 s, OK (both new or
  changed tests among them).

## Question 3: the escapes and the real output on P

- Audit ML's 127 escapes (`$S/auditor-ml/esc/*.vpr`), one invocation per tree (the token-level check included):
  P's output and T's output are byte-identical (`cmp X/out-port-esc.txt X/out-priv-esc.txt`): 409 problems, 106 files
  refused, the same 106. Every escape T refuses, P refuses, with the same messages. The 20 escapes the account
  refuses (21 account messages; the 11 formerly clean ones among them) are refused by it in P too; the comparison
  fires on none.
- 21 files lint clean in both trees (the same 21): the 8 controls (`g00`, `h00`, `k10`, `p00`, `w00`, three `z0_*`)
  and 13 that are not Part M's: `p01`-`p04`, `v01`, `v02`, `w02`, `w04` (Audit ML N1, the listed `__wf` admission),
  `y10` (N2), `x10` (N3), `y03` (N4), `x15`, `y09` (note 2 below).
- Real Part M output on P: `$S/lint-owner-m2/vpr3` 86 files: `lint_viper: 86 files clean`, rc 0;
  `$S/m3/st/ma_*.vpr` 39 files: `lint_viper: 39 files clean`, rc 0.

## Notes

1. Units judged once per allocation table (`_lint_vpr_variants`, P:21041-21129): by reading, a report at
   `program_start`'s head made by one table's run only is dropped when another run read the whole group and is
   silent. The clearing run is then one in which the copy and `lint_globals` agree, so its own account stands; and
   neither predicate reads the tables as far as I read. Not tested: 0 of the 423 files have two or more variants.
   What would settle it: a graft of an entry-arguments program with two colliding structure allocations, run with
   the lying copy.
2. `x15_decl_amt_in_loop` (an unused `var amt_1: Perm` in the entry's loop) and `y09_use_row_loc_x` (the use row's
   `assert` restated over `loc(block_of(t__0), 0)`) lint clean in T and P alike and are not named in Audit ML's
   report; `p02`-`p04` are `requires` lines in a `__wf` method (N1's family). Not determined here whether `y09`'s
   restated check is as strong as the original (it is an `assert`, not an assumption); older than this port and
   outside its scope.
3. The ported state is uncommitted in the worktree (four modified files, `testdata/part_m_args/` untracked); what I
   audited is the ref e920ec92, and the worktree equalled it at 16:09Z.
4. ML2's notes N2-N5 are unchanged by the port (no line of those paths differs between T and P).

## Reproduced / not reproduced

Reproduced: the T-against-P diffs of all four script files and the corpus directory; base-to-T and base-to-P line
counts; P and T over the 127 escapes (identical output); P over vpr3 (86 clean) and `ma_*` (39 clean);
`EntryArgsTests` 33 OK; the ablation behaviour the SF1 twin asserts, on 423 files instead of the twin's 3.
Not reproduced: the 2752-test run, the `arg-*` mutant battery, the corpus runs over `base/st`, `m3/st`, `base/vpr`,
`m3/vpr` (4626 / 4665 / 12100 / 12186 files), `lintcmp.py`, the token-table corpus test, and that `port.diff` as a
file equals the ref's diff (checked by content instead: worktree = ref, ref = T + the hunks above).
Not got to: `lint_mutate.py`'s 51 `arg-*` classes line by line (identical to T, which ML2 also did not read line by
line); a multi-variant unit (note 1).
