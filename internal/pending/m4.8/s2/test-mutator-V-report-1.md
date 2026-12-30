# test-mutator-V, M4.8 session 2, instance 1: F18's shapes as tests

**Verdict: done. All eleven outcomes are as the note says (no difference to report). 11 new files in tests/memory (run_tests 42 passed, 0 failed) and 1 pair held for the join. 9 new-shape mutation survivors, each with a reason, none closed by a further twin. No soundness finding, no src/ change, no commit, no counsel call.**

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8

## The eleven programs (W/build/cerastes, c23 and c++20 alike; outputs in W/build/m4.8/s2/v/f18/)
| program | outcome |
|---|---|
| i_a | error permission L14 |
| i_b | rejected unsupported_expression L7 (literal count) and L14 (p[e].x in invariant) |
| i_b2 | rejected unsupported_expression L8 (counted structures) and L15 |
| ii | rejected pure_function L4 |
| ii_b | rejected unsupported_annotation L13 |
| iii_a, iii_b, iii_c, iii_d | verified |
| iv_a | error check L16 (needs S20) |
| iv_b | verified |

## Files (under W/tests/memory/)
| shape | positive | negative/ |
|---|---|---|
| iii-a, iii-d | ptr_local_loop_reassigned_array.c | _wrong.c: out-of-bounds L20, check L37 |
| iii-b, iii-c | ptr_local_loop_reassigned_param.c | _wrong.c: out-of-bounds + permission L22 (one read), postcondition L42 |
| iv-b | struct_owning_framed_loop_member.c | _wrong.c: check L28 (written member not kept) |
| i-a | heap_struct_array_member_inv_read.c (way out) | _false_alarm.c: permission L23; _wrong.c: invariant-entry L27, uninitialized L47, permission L69 |
| i-b, i-b2 | (twin: the i-a positive) | heap_struct_array_loop_inv_reject.c: 4 rows unsupported_expression |
| ii-b | (twin: const_stat_scalar_reads_param.c) | pure_apply_array_member_address_reject.c: unsupported_annotation L23 |

- **(ii): nothing written.** `negative/reject_pure_struct_pointer_parameter.c` pins the same refusal (pure function with a structure-pointer parameter, refused at the function's line).
- (i-b): `negative/forall_struct_loop_reject.c` holds the same text under a quantifier only; no pin had the direct read, hence the new one.
- **(i-a) way out:** `int *q = p->v;` and `q == p->v && q[0] == 1` in the invariant verifies. A written `cerastes_owns(*p)` or `owns(p->v)` does not (permission at entry); `owns(p->v[0])` and `reads(*p)` are refused. Probes c23 only.
- **(iv-a):** W/internal/pending/m4.8/s2/join-tests/ (README: where the files go, expected joined outcomes). Today: positive check L26, negative check L26 and L27; expected joined: verified, check L27. Not run joined.

## Expect lines of new tests corrected after their first run (no existing test touched)
- array_wrong second row: pre-registered permission for a dropped `pk == &a[0]` conjunct; that reports at four lines, so the mutation became a false value (`check`).
- param_wrong: first row pre-registered permission, measured out-of-bounds and permission; second row moved from the `ensures` line to the `return`.
- Code fixes after the first run (warnings, and a C++ refusal of `?:` over `const int`): q / seen / v used in code; line numbers followed.
- heap_..._wrong got two more functions for mutation survivors (rows registered from c23 probes).

## Mutation (covering classes, 1 job; W/build/m4.8/s2/v/owed.md; --new-vs session 1's base/vpr)
89 valid mutants of 5 tests, 41 groups; 29 covering groups unkilled: 20 old shapes, **9 new**, no further twin, reasons by reading:
| groups | survivor | reason |
|---|---|---|
| 4 (false_alarm V123, V124: clause-dropped and bound-widened) | the invariant's value and initialized clauses | shadowed: the expected permission row of the same read reports first |
| 1 (wrong V162, clause-dropped) | `!(0 < 0 || len(member(p,0)) < 0)` | a row C cannot reach (always true) |
| 1 (wrong V361, clause-dropped) | `q[0] <= 2147483647` | true by the type (the function is there for `uninitialized`) |
| 2 (wrong V164, V361, bound-widened) | `0 <= i && i <= 4` of the program's invariant | no obligation of these programs uses i's bound; the bound is the program's, not the encoder's |
| 1 (array_wrong V97, assert-dropped) | the `check` the twin adds (`pk[i + 1] > 0`) | true wherever reached; the test's error is the read's |
That other tests of the suite kill these shapes is NOT measured.

## Part N's nine note tests
They were among the mutated set: mutants-p-n.md l.129 ("the 9 internal-note tests of Commit 2") and test-mutator-H-report-4 item 3. The result files are no longer on disk; by the record, not re-checked, not re-run.

## Checks
- `run_tests.py -j 2` over the 11 files, final form: 42 passed, 0 failed (native-ok clang and GCC). `--check-headers`: 16784 ok.
- `lint_viper.py` over their kept Viper (W/build/m4.8/s2/v/vpr, CERASTES_JOBS=1): 18 files clean.
- `run_contracts.py` levels 1 and 2: not run, no new verified file (or join file) has a `main`.
- Not run: check.sh, clang4, strengthening mutation classes, anything on the joined tree.
