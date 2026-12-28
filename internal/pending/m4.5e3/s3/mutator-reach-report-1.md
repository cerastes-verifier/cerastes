# mutator-reach report 1 (M4.5e3 session 3)

Binaries: S/frozen/b1 (through S/mutator-reach/b1_run_tests.py, which points run_tests.py at S/frozen/b1/env.sh).
No counsel call. No must-fail verified. Nothing unsound seen.

## Files (new, git add -N; W = the worktree)
| file | rows expected and seen (c23 and c++20) |
|---|---|
| tests/memory/forall_check_scalar_reach.c | verified, native-ok |
| tests/memory/negative/forall_check_scalar_reach_past.c | out-of-bounds L20 |
| tests/memory/forall_struct_check_reach.c | verified, native-ok (disjunction before `&&`; negated conjunction as `?:` condition; `!(range && used) \|\| v >= 0`) |
| tests/memory/negative/forall_struct_check_reach_wrong.c | uninitialized L40, L51, L62; out-of-bounds L70 twice |
| tests/memory/negative/forall_struct_loop_member_false_alarm.c | permission L31 (question 1981's limit; twin: forall_struct_loop_sites.c) |

Final run: 22 passed, 0 failed (out/run4.log). lint_viper on their 10 Viper files (W's lint as it stood): clean.
`run_tests.py --check-headers`: 15169 of 15169 ok. Not run: the whole suite, the mutation check, scripts/test_run_tests.py.

## Items 2 and 3, the emitted rows
Flag rows of `.v` read in the Viper: for the disjunction and the negated conjunction the antecedent holds the site's range and the
`0 <= k && k < m` part only, nothing of `used` or `k == 0`; for the wrapped conjunction it holds the range part, `used` left out.
In the must-fails the claim on `.v` is `v >= 0 || v < 0`, true of every value: a lost flag row would have nothing else to stop the program.
(Reasoned from the text; I did not plant a fault.)
Scalar form of item 2: none written. In one array the guard's own read of the element already asks it initialized, so a lost row is not
observable; with two arrays a guard that reads memory is refused (forall_reject_multi_class_memory_guard.c).

## Item 4
The limit has a program: `p = &o.t` then an invariant over `p[k].x`; the framing row is `... ==> false`.
Two things make it: an assigned parameter's range is no place of the loop, and a structure local frames no member read.
Contrasts (S/mutator-reach/probe/): a `check` instead of the loop verifies; `p = q` (q has a range) in the loop verifies; without the assignment verifies.

## Item 5: the measurement (emitted by the tool; local `struct W v[2]`; default provers, 16 seen on the command line of other runs; memrun)
Load was 16 to 45 at the starts and 51 to 57 afterwards (32 threads; S15's full check and the auditors). No quiet rerun: read the times as upper bounds.
| program | std | limit | result |
|---|---|---|---|
| 8 members, `check`, one value wrong | c23 | 300 | no answer, exit 3, 300.2 s |
| 8 members, `check`, one value wrong | c++20 | 300 | no answer, exit 3, 300.4 s |
| 8 members, `check`, one unwritten | c23 | 300 | no answer, exit 3, 300.1 s |
| 4 members, `check`, one value wrong | c23 | 300 | `check` at its line, exit 1, 43.4 s |
| 4 members, `check`, one unwritten | c23 | 300 | `uninitialized`, exit 1, 27.1 s |
| 8 members, `check`, **all right** | c23 | 300 and 900 | no answer, exit 3 |
| 8 members, `check`, **all right** | c++20 | 300 | no answer, exit 3 |
| 4 members, `check`, all right | c23 | 300 | verified, 13.4 s |
| 8 members, no `check` (the pure function stays) | c23 | 300 | verified, 265.2 s |
| 8 members, the pure function, no array | c23 | 300 | verified, 5.2 s |
| 8 members, **16 writes only: no quantifier, no pure function** | c23 | 300 | **no answer, exit 3** |
| the same, binaries of the base commit (frozen/base1) | c23 | 300 | **no answer, exit 3** |
| 4 members, 8 writes only | c23 | 300 | verified, 10.2 s |
The failing message: `cerastes: error: Silicon did not finish within 300 seconds (--timeout)`; peak memory of the timed process under 1 GB.

**What this changes (for the orchestrator).** The page's "may end without an answer (exit status 3)" is true at 8 members, but the cost is
not the quantifier's alone: a local array of two 8-member structures with 16 writes and nothing else does not finish here, on the base
commit too (old behaviour, not this session's). A correct 8-member `check` also did not finish in 900 s. Counsel's ground "8 members,
39 to 54 s verify today" (T-S, hand-built Viper) was not met by the tool here. I would (1) word the page's limit about local arrays of
large structures, with or without a quantifier, (2) put these rows in internal/notes/m4.8.md, (3) rerun the writes-only program on a quiet
machine before quoting a number.

## Changes after a first run (question 160)
Pin file only: `(void)(p == NULL);` added on the line of the assignment (front-end warning "p set but never used", which fails a test;
c23 had passed with `(void)p`, c++20 had not) and the Pins line reworded after the contrasts. No expect line changed after a run.

## To note
- One `cerastes verify` of the pin ran outside memrun (my slip, output discarded, it finished). All other runs went through memrun.
- No process of mine is left (the slice's live ones are the auditors').
