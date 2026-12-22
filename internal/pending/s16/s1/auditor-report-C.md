# Audit C (S16 session 1, lane C): two lends that keep the text of before question 668

Auditor: soundness-auditor (fresh instance). Written 2026-12-22T20:13Z, inside the 45-minute box (started 19:46Z).
S = build/s16/s1 of the s16 worktree. Audited: `git diff 3dedd2fca1f7^ 3dedd2fca1f7 -- src tests` in `S/audit-c1-wt`, binaries `S/frozen/c2`
against `S/frozen/base` and `S/frozen/pre668`. Probes, scripts and every output: `S/audit-c/` (`ac1.c` ... `ac10.c`, `gen.sh` = Viper through the
timeout hook, `run.sh` = Silicon under `lane-c.slot`, logs `run1.log` ... `run7.log`, `out/`, `gen/`).
Marks: [R] read in code or in output I produced; [I] inferred.

## 0. Verdict: passed with should-fix. Blocking list (question 790): empty.

- **Question 1 (the one-round question): no correct program found that verifies on the base and that c2 sends to an error.** [R] 48 correct
  shapes that take the older text were run through Silicon on c2 in c23 and all verify; 42 of them also in c++20. Where base was run
  (ac1, ac2) its output is the same as c2's.
- **Question 2: no wrong program verified; the older text is the pre-668 text, whole.** [R] c2's Viper is byte-identical to pre668's in every
  method whose lends are all "older" (v, d and lv amounts and the rows that repeat them); 12 keeping twins report `permission` alone.
- One should-fix must be done before the tests are committed (finding 1: a new test and its twin fail in c++20 for a front-end warning,
  on the base as well: a defect of the test's body, not of the rule). Three notes.

## 1. Findings

1. **should fix (before the 26 tests land; `check.sh` would be red; not a 790 matter).**
   `tests/memory/heldgroup_alias_reads_kept_loop_abort.c:29` and its twin
   `tests/memory/negative/heldgroup_alias_reads_kept_loop_abort_vacuity.c:29`: in c++20 the front end prints
   `warning #550-D: variable "v" was set but never used` (`char v = 0;` ... `v = q[0];` ... `(void)v;`), and `run_tests.py` fails a test with
   a warning ("tests are warning-free").
   - [R] test-mutator-c's own run on c2 (`S/test-mutator-c/c2/heldgroup_alias_reads_kept_loop_abort.log`): `FAIL ... [c++20] a front-end
     diagnostic in a run that reached Silicon`, 9 passed, 1 failed.
   - [R] Reproduced with the timeout hook (no Silicon): 1 warning in c++20 and 0 in c23, for the test and for the twin, on c2 **and on base**.
   - [R] The verifier's verdicts are the expected ones (`S/audit-c/run7.log`, c2, c++20): the test exit 0 `verified (4 functions)`, the twin
     exit 1 with `check` at line 37 alone; both with the warning.
   - Expected: both pass in both modes. Actual: both fail in c++20 on the warning. Neither unsound nor fail closed: a test defect.
     Fix in the test body (use `v`, for example `CERASTES_CHECK(v == 97)`, or drop it), never in the `expect:` line; the reason goes in the
     header (rule 12).
2. **note (documents, invariant 6): (T) as built is narrower than the record's sentence**, all in the fail-closed direction (the own amount,
   which is the base's text). `src/vir/lower.cpp` 13840-13946 (`calls_in`, `nothing_runs`, `calls_run_last`). Record 0075 item 9 says "the
   lending call is not inside another call's argument"; the code takes a call only when it is the ONLY call among its statement's
   expressions (13866-13875), counts a `pure` function's application as a call (13851), treats `break`, `continue`, an array fill or copy
   and a lemma call as "not clean" (13927-13933), never takes a call in a loop's condition or clauses (13917-13919), and walks
   `do { } while (0)` as straight-line code (13904-13916). il-analyst-c3 lists these (its §3); the record does not. State them in the
   record's (T) paragraph.
   - [R] Probes that show the stricter reading keeps the base's Viper: `ac4.c` `d_arg_of_call`, `d_break`, `d_loop_cond`.
3. **note (test robustness): the self-test's text check for "older" is the absence of one string.** `src/viper/selftest_cases79.inc` 210-236:
   a case passes as "older" when no `t__N := ` line holds `? (write / <share>) : none`, with `share` defaulting to "2". A case built with
   another share (a second literal) would pass as "older" whatever the lend's text.
   - [R] Not vacuous today: I replayed the check over il-analyst-c3's 23 generated `s16c_*.vpr` (`S/il-analyst-c3/st`) with the expectation
     swapped, and every case flips to a failure (no case passes both ways or neither); every older-expected case has only `write / 2`
     shares and at least one bound line.
   - Suggested: for "older", fail on any `: none` group term on a line that binds a lend's amount, whatever the share.
4. **note (machine share, for the orchestrator).** [R] `S/test-mutator-b/worker.sh B lane-c.slot` (pid 3753825, 70 minutes old at 19:56Z) also
   takes lane C's slot, beside test-mutator-c's sweep and its `run_tests.py`; each of my runs waited one to two minutes for it.

Not findings (checked, in order): the C2 line of `older_text` (lower.cpp 19283) returns before C1's `owns` test (19299-19308); with the promise
an `owns` atom of the caller on the same place is a contradictory contract, so no case exists [I]. The message under the older text names
the group and not `*p` (base prints "returns without the permission to read `*p`"): the record lists it (M8).

## 2. What I ran (all [R]; one Silicon run at a time under `lane-c.slot`; 18 Silicon runs)

| probe | content | c2 | base |
|---|---|---|---|
| `ac1.c` c23 | C1 (a predicate unit), 17 correct shapes with the older text + `c1_viah` (callee holds a group only through its callee: Viper = base) | exit 1: ONE error, `ac1.c:56`, in my callee `gtouch`'s own body (a probe defect: `(void)p` under a guarded `reads`); all 18 `c1_*` verify | same output |
| `ac2.c` c23 | C2 (no predicate), 16 correct shapes | exit 1: the same probe defect at `ac2.c:40`; all 16 `c2_*` verify | same output |
| `ac1p.c`, `ac2p.c` c++20 | the same shapes, the defect removed | verified (28 functions); verified (22 functions) | not run (Viper differs from base in the same methods as c23) |
| `ac9.c` c23, c++20 | C1: `?:`, `&&`, a comma, a callee without a body, `break` in `do {} while (0)`, `return` in a real `do`/`while` and in a `for`, two lends in sequence, a literal read before the lend | verified (12 functions), both modes | not run |
| `ac8.c` c23 | C2 beside a read-only array only (no literal, so the lend has no cap), a second and third parameter that may be the lent cell, mixed sites in one call, a loop | verified (8 functions) | not run |
| `ac5.c` c23 | function-level `decreases` with a recursive callee (older text); `reads(p[1])` promised beside an unpromised `reads(*q)` with `if (q == p) keepr(p)` (Viper = base) | verified (6 functions) | not run |
| `ac6.c` c23, c++20 | 7 C1 keeping twins (plain, `return` in a loop, `do {} while (0)`, pointer local, two parameters, lend in an `if` condition, `int` beside a read-only array) | exit 1: 8 `permission` (one per keeping return), nothing else, both modes | exit 3: 7 internal checks beside the 8 `permission` |
| `ac7.c` c23, c++20 | 5 C2 keeping twins (plain, `q` declared in a loop, `int` read-only array, two parameters both equated, nested `if`) | exit 1: 5 `permission`, nothing else, both modes | exit 3: 5 internal checks |
| `ac4.c` c23, c++20 | 28 shapes C2 must NOT identify + 1 control | Viper = base for all 28; only `d_control` differs, both modes | (hook only, no Silicon) |
| `ac10.c` | a `reads` atom beside a predicate instance in the lending function's contract | front-end reject (decision 0069 item 4) on all three builds | |

The shapes of `ac1`/`ac2` (briefing item 1): the value of `*p` framed across a callee whose `ensures` says nothing of it (`CERASTES_CHECK(*p == a)`
after the call; `*p == cerastes_old(*p)` in the `ensures`); two parameters that may be one cell, the promise on one and on both; a nested
scope with an address-taken local that ends between the call and the return; a cell declared from the call's result; a store through an
`owns` parameter of the call's result; the lend in an `if` condition; `return` inside a loop; a callee that gives back under a guard the
caller makes true; a guarded `requires`; a callee with `ensures(false)` (the keeper that ends the path itself); the pointer local of 670;
a literal read after the lend; two lends in two arms; `int` beside a read-only array; `*p` read in the returning expression; for C2 also a
chain of two locals with the sides swapped, `q` declared inside a loop, a second literal of the same bytes, `p == q && r2 == q`, a lend of
`p` and of an unequated `r2` in one call, the `else` arm at the own amount.

## 3. The briefing's questions

1. **A correct program that verifies on the base and fails on c2: none found** (§2). By reading [I]: outside the model where the lent cell is
   the group's, the two texts lend the same amount; in that model the older one draws at most half the group's share, which the call gives
   back (state as before, and the cell's value stays known through the group's own chunk: `c1_frame`, `c2_frame`, `c1_old`, `c2_old`
   verify) or keeps (then the promise fails every return, and a path that does not return needs a call or a loop, which (T) sees: every
   call is an `Expr::Kind::Call`/`Apply` or a `GhostCall`, every loop a `Stmt::Kind::While`; `calls_in` follows all of `a`, `b`, `c`, `args`,
   and `nothing_runs` names every `Stmt::Kind`). C++ mode: I found no call the statement tree does not show; a member function call is in the encoder's list of unsupported
   expressions (`encode.cpp` 194-196) [I: read, not probed], and the three c++20 files of correct shapes verify.
2. **Can a wrong program verify: no case; the older text is pre-668's.** [R] `S/audit-c/gen/{pre668,c2}`: c2's Viper differs from pre668's
   only in methods that hold an own-amount lend (`c1_viah`; `c2_two_maybe` site `r2`; `c2_else` the else arm; `s_twice_seq` the first lend;
   `g_pair` site `r2`; `e_elem`), one line or one row group each; every all-older method is identical (ac1, ac2, ac5 to ac9 in c23; ac1p,
   ac2p in c++20). No lend mixes texts: `older_text` makes `own_param` return -1 (lower.cpp 19330-19332), which switches the liveness, value
   and flag amounts together (19400-19441), and it is false for a range site (19274). One CALL can hold an older site and an own site
   (`c2_two_maybe`, `g_pair`): both verify. The soundness of the pre-668 text itself is the record's; I did not re-derive it.
3. **The predicate test against the driver's line test: no file where they disagree** [R by reading]. `predicate_decl` runs for every
   `f.predicate` before any function is lowered (lower.cpp 977-987) and either pushes one `out_.predicates` entry or raises an internal
   error (10062-10141); `emit.cpp` 504/509 are the only places that print a line starting `predicate `, one per entry; the driver tests
   exactly that (`src/driver/silicon.cpp` 56-72, 88). `ac1` has one such line and takes C1; `ac2` has none and C1 is not taken. I built
   no file that tries to forge the line (no emitter path prints user text at column 0 without `//`) [I].
4. **C2's test: no call reached where the alias does not hold** [R] (`ac4.c`, Viper = base in both modes): `q++`, `q += 1`, `q` assigned
   in an expression and in the branch, `q`'s address taken, `p` and the pointer local assigned, `!(p != q)`, `(p == q) == 0`, `p != q`,
   the `else` arm, after the `if`, another parameter lent in the branch (also when `r2 == p` was tested), `while (p == q)`, `?:`, a shadowed
   `p` and a shadowed `q`, `q` from a parameter, `q` from an assigned local, `"abc" + 1`, `q` assigned after its declaration, `||`,
   `(p == q && c) || c`, `&`, the lend as another call's argument, `break` after the lend, the lend in a loop condition. A label and a
   `switch`: by reading only (`equated_in_then` 14071-14083; `refused` 13920-13925) and by il-analyst-c3's self-test cases. C mode's
   `ToBool(BoolToInt(..))` is the form of every c23 probe. The structure test stands before the C2 line (19279 before 19283: finding 3 of
   the advisor is closed) [R by reading].
5. **The gain** [R]: 12 keeping twins of my own (§2) report `permission` alone on c2 in both modes and exit 3 on base (c23). `p3` and
   `w8k` by name: not rerun by me. **The 26 tests**: not rerun by me; test-mutator-c's run on c2 (`S/test-mutator-c/c2/run26.log`, read at
   20:14Z: 21 of 26 lines, still running) shows 20 files at exit 0 and one at exit 1, finding 1's; its twin was not yet in the log. Headers read [R]: 13 `verified` (with `native-ok`), 5 `permission`, 8
   `check`, all `mode: c23, c++20`, every negative with its `twin:`. **The self-test's changed check** still fails when the text is wrong
   (note 3) [R].
6. **C++ mode** [R]: five files on c2 in c++20 (ac1p, ac2p, ac9: 42 correct shapes verified; ac6, ac7: 12 keeping twins `permission` alone),
   ac4's identification in c++20 by Viper identity.

## 4. Not checked
- The predicate sweep over the 133 `heldgroup_*` files: no triage was in when I finished.
- The VIR self-test binary (4861 cases), the regeneration (25660 files, 0 differ) and il-analyst-c3's 36 Silicon runs: not rerun; taken
  from its report.
- base in c++20 and base for ac5, ac8, ac9 (c2 verifies them, so question 1 does not need it).
- A lending function that holds or unfolds a predicate instance: its contract form is refused (ac10); an instance obtained in the body
  from a callee was not tried.
- A label inside the then-branch and a `switch`/`goto` elsewhere in the function, through Silicon (reading only).
- A structure pointee under C2 (reading only), a pointee that is a pointer, a member function (refused).
- The time rule of the plan's §4; the lint (record 0067) over the new Viper; `scripts/format.sh --check`.
- Whether Silicon's verdicts are stable over repeated runs (each program ran once per build and mode).

## 5. Processes and files
None of mine running. Nothing written outside `S/audit-c/`, `S/auditor-c-state.md` and this report; `git status --short` of the s16
worktree shows only the entries it had at the start. Advisor not called.
